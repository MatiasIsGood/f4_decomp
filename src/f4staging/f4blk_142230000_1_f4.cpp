// src/f4staging/f4blk_142230000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142231050
namespace f4m_142231050 {
struct VU_142231050 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_142231050(uint32_t u) : VUInt(u) {}
};

struct Value_142231050 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_142231050 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe2U) | 2U;
        value = VU_142231050(u);
    }
};

struct VM_142231050 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_142231050 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_142231050 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_142231050 DAT_1465802d0;

struct UnboxResult_142231050 {
    VM_142231050* vm;
    Value_142231050* result;
    uint32_t val;
    UnboxResult_142231050(VM_142231050& v, Value_142231050& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_142231050() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x142231050
void FUN_142231050(
    const void*,
    VM_142231050& vm,
    const ThunkInfo_142231050& ti,
    Value_142231050& result
) {
    UnboxResult_142231050 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + DAT_1465802d0.adj;
    DAT_1465802d0.fn(self, ur.val);
}
}   // namespace f4m_142231050

// @f4 0x1422312b0
namespace f4m_1422312b0 {
struct RefObj_1422312b0;
extern void FUN_1420c6790(RefObj_1422312b0* obj);
struct CheckResult_1422312b0 { bool result; };
struct Value_1422312b0;
struct VM_1422312b0;
extern CheckResult_1422312b0* FUN_142087060(const Value_1422312b0* val, CheckResult_1422312b0* cr, int32_t& out);
extern void FUN_1420852c0(VM_1422312b0* vm, const void* ti, Value_1422312b0* dst, const Value_1422312b0* src);
extern uint8_t DAT_142ed8680[];
extern void FUN_1420c6b30(Value_1422312b0* val);
extern void FUN_1420c6890(Value_1422312b0* val);
extern void FUN_142081560(Value_1422312b0* val, RefObj_1422312b0* obj);

struct RefObj_1422312b0 {
    uint8_t unk00[0x20];
    uint32_t refCount;
};

struct SPtr_1422312b0 {
    RefObj_1422312b0* pObject;

    __forceinline SPtr_1422312b0(RefObj_1422312b0* p = 0) : pObject(p) {
        if (pObject) {
            ++pObject->refCount;
            pObject->refCount &= 0x8FBFFFFFu;
        }
    }
    __forceinline SPtr_1422312b0(const SPtr_1422312b0& o) : pObject(o.pObject) {
        if (pObject) {
            ++pObject->refCount;
            pObject->refCount &= 0x8FBFFFFFu;
        }
    }
    __forceinline ~SPtr_1422312b0() {
        if (pObject && !(((uintptr_t)pObject) & 1u)) {
            RefObj_1422312b0* p = pObject;
            uint32_t rc = p->refCount;
            if (rc & 0x3FFFFFu) {
                p->refCount = rc - 1;
                FUN_1420c6790(p);
            }
        }
    }
};

struct VU_1422312b0 {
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
    __forceinline VU_1422312b0() {}
};

struct Value_1422312b0 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_1422312b0 value;
    __forceinline Value_1422312b0() : flags(0), bonus(0) {}
    __forceinline bool IsWeakRef() const { return (flags & 0x200u) == 0x200u; }
    __forceinline ~Value_1422312b0() {
        if ((int)(flags & 0x1Fu) > 9) {
            if (IsWeakRef()) {
                FUN_1420c6b30(this);
            } else {
                FUN_1420c6890(this);
            }
        }
    }
    __forceinline void AssignUnsafe(const SPtr_1422312b0& v) {
        SPtr_1422312b0 tmp(v);
        FUN_142081560(this, tmp.pObject);
    }
};

struct VM_1422312b0 {
    uint8_t unk00[0xA8];
    bool handleException;
};

struct BaseA_1422312b0 { uint64_t a; };
struct BaseB_1422312b0 { uint64_t b; };
struct Target_1422312b0 : BaseA_1422312b0, BaseB_1422312b0 {};

typedef void (Target_1422312b0::*MethodPtr_1422312b0)(SPtr_1422312b0&, void*, int32_t);
extern MethodPtr_1422312b0 DAT_14657ffb0;

struct UnboxBase_1422312b0 {
    VM_1422312b0* vm; Value_1422312b0* result; SPtr_1422312b0 r;
    __forceinline UnboxBase_1422312b0(VM_1422312b0& v, Value_1422312b0& res) : vm(&v), result(&res), r(0) {}
    __forceinline ~UnboxBase_1422312b0() { if (!vm->handleException) { result->AssignUnsafe(r); } }
};
struct UnboxArgV1_1422312b0 : UnboxBase_1422312b0 {
    void* a1;

    __forceinline UnboxArgV1_1422312b0(VM_1422312b0& v, Value_1422312b0& res, uint32_t argc, const Value_1422312b0* argv, void* d1)
        : UnboxBase_1422312b0(v, res), a1(d1) {
        if (argc > 0) {
            Value_1422312b0 tmp;
            FUN_1420852c0(&v, DAT_142ed8680, &tmp, &argv[0]);
            a1 = tmp.value.vptr.p1;
        }
    }
};
struct UnboxArgV2_1422312b0 : UnboxArgV1_1422312b0 {
    int32_t a2;

    __forceinline UnboxArgV2_1422312b0(VM_1422312b0& v, Value_1422312b0& res, uint32_t argc, const Value_1422312b0* argv, void* d1, int32_t d2)
        : UnboxArgV1_1422312b0(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            CheckResult_1422312b0 cr; FUN_142087060(&argv[1], &cr, a2);
        }
    }
};

struct ThunkInfo_1422312b0 {};

struct ThunkFunc2_1422312b0 {
    static void Func(const ThunkInfo_1422312b0& ti, VM_1422312b0& vm, const Value_1422312b0& _this, Value_1422312b0& result, uint32_t argc, const Value_1422312b0* argv);
};

// src: PC_PDB_2019 0x1422312b0
void ThunkFunc2_1422312b0::Func(const ThunkInfo_1422312b0& ti, VM_1422312b0& vm, const Value_1422312b0& _this, Value_1422312b0& result, uint32_t argc, const Value_1422312b0* argv) {
    Target_1422312b0* obj = (Target_1422312b0*)_this.value.vptr.p1;
    UnboxArgV2_1422312b0 args(vm, result, argc, argv, 0, 0);
    if (!vm.handleException) {
        (obj->*DAT_14657ffb0)(args.r, args.a1, args.a2);
    }
}
}   // namespace f4m_1422312b0

// @f4 0x142231420
namespace f4m_142231420 {
namespace Scaleform { namespace GFx { namespace AS3 {
class VM {
public:
    bool IsException() const { return HandleException; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    bool HandleException;   // a8
};
struct ThunkInfo;
class Value {
public:
    enum { kKindMask = 0x1f, kBoolean = 1, kUInt = 3, kNumber = 4 };
    union V {
        V() {}
        V(bool v) { VB = v; }
        V(double v) { VNumber = v; }
        double VNumber;
        bool VB;
        uint32_t VU;
        struct { void* p1; void* p2; } VS;
    };
    void SetBool(bool v) {
        Flags = (Flags & ~kKindMask) | kBoolean;
        value = V(v);
    }
    void SetNumber(double v) {
        Flags = (Flags & ~kKindMask) | kNumber;
        value = V(v);
    }
    void* GetObject() const { return value.VS.p1; }
    uint32_t Flags;   // 00
    void* Bonus;      // 08
    V value;          // 10
};
double FUN_1421ae900();   // NumberUtil::POSITIVE_INFINITY (folded)
namespace Instances { namespace fl_display {
class DisplayObject { public: virtual ~DisplayObject(); };
}}
namespace Instances { namespace fl_events {
class ObjectBase { public: virtual ~ObjectBase(); };
class ArrayBase { public: virtual ~ArrayBase(); };
class KeyboardEvent : public ObjectBase, public ArrayBase {
};
}}
template <class T, int N, class R>
class ThunkFunc0 {
public:
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};
template <class T>
class UnboxArgV0 {
public:
    UnboxArgV0(VM& _vm, Value& _result) : vm(_vm), result(_result), r() {}
    __forceinline ~UnboxArgV0() {
        if (!vm.IsException())
            result.SetBool(r);
    }
    VM& vm;
    Value& result;
    T r;
};
}}}

using namespace Scaleform::GFx::AS3;
extern "C" void (*DAT_14657fc00)(void* self, double& result);   // Method (member pointer code)
extern "C" int DAT_14657fc08;                                   // Method (this adjustment)
template <>
class UnboxArgV0<double> {
public:
    UnboxArgV0(VM& _vm, Value& _result) : vm(_vm), result(_result), r(FUN_1421ae900()) {}
    __forceinline ~UnboxArgV0() {
        if (!vm.IsException())
            result.SetNumber(r);
    }
    VM& vm;
    Value& result;
    double r;
};

// src: PC_PDB_2019 0x142231420
template <>
void ThunkFunc0<Instances::fl_display::DisplayObject, 10, double>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*) {
    void* self = obj.GetObject();
    UnboxArgV0<double> args(vm, result);
    DAT_14657fc00(static_cast<char*>(self) + DAT_14657fc08, args.r);
}
}   // namespace f4m_142231420

// @f4 0x142231490
namespace f4m_142231490 {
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

namespace Instances { namespace fl_media { 
class SoundTransform : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_display { 
class Sprite : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::Sprite::*DAT_1465807d0)(SPtr<Instances::fl_media::SoundTransform>& result);

// src: PC_PDB_2019 0x142231490
template <>
void ThunkFunc0<Instances::fl_display::Sprite, 6, SPtr<Instances::fl_media::SoundTransform> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::Sprite* obj = static_cast<Instances::fl_display::Sprite*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_media::SoundTransform> args(vm, result);
    (obj->*DAT_1465807d0)(args.r);
}
}   // namespace f4m_142231490

// @f4 0x142231540
namespace f4m_142231540 {
struct VU_142231540 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_142231540(uint32_t u) : VUInt(u) {}
};

struct Value_142231540 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_142231540 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe3U) | 3U;
        value = VU_142231540(u);
    }
};

struct VM_142231540 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_142231540 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_142231540 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_142231540 DAT_146580390;

struct UnboxResult_142231540 {
    VM_142231540* vm;
    Value_142231540* result;
    uint32_t val;
    UnboxResult_142231540(VM_142231540& v, Value_142231540& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_142231540() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x142231540
void FUN_142231540(
    const void*,
    VM_142231540& vm,
    const ThunkInfo_142231540& ti,
    Value_142231540& result
) {
    UnboxResult_142231540 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + DAT_146580390.adj;
    DAT_146580390.fn(self, ur.val);
}
}   // namespace f4m_142231540

// @f4 0x1422315b0
namespace f4m_1422315b0 {
// Scaleform GFx AS3 method thunk: coerces the first argument to an object of the parameter's class and,
// unless that raised an exception, calls the native method, which writes the result value itself.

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

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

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
    void* GetObject() const { return value; }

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
    void* value;
    void* value2;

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

// Converted arguments of a one-argument native method that writes its result value directly.
template <class T, const TypeInfo& TI>
struct UnboxArgV1Object
{
    UnboxArgV1Object(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(0)
    {
        if (argc > 0)
        {
            Value v;
            Impl::CoerceInternal(vm, TI, v, argv[0]);
            a0 = static_cast<T*>(v.GetObject());
        }
    }

    VM& _vm;
    Value& Result;
    T* a0;
};

// The native-method thunk for method N of T, returning R and taking A0.
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_geom { 
class Rectangle : public AS3::Object
{
};
}}

namespace Instances { namespace fl_display { 
class Stage : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern const TypeInfo DAT_142f09060;
extern void (Instances::fl_display::Stage::*DAT_146580910)(Value& result, Instances::fl_geom::Rectangle* a0);

// src: PC_PDB_2019 0x1422315b0
template <>
void ThunkFunc1<Instances::fl_display::Stage, 12, const Value, Instances::fl_geom::Rectangle*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_display::Stage* obj = static_cast<Instances::fl_display::Stage*>(_this.GetObject());
    UnboxArgV1Object<Instances::fl_geom::Rectangle, DAT_142f09060> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*DAT_146580910)(args.Result, args.a0);
}
}   // namespace f4m_1422315b0

// @f4 0x1422316d0
namespace f4m_1422316d0 {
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

extern void (Instances::fl_display::DisplayObject::*DAT_14657fea0)(double& result);

// src: PC_PDB_2019 0x1422316d0
template <>
void ThunkFunc0<Instances::fl_display::DisplayObject, 52, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_display::DisplayObject* obj = static_cast<Instances::fl_display::DisplayObject*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*DAT_14657fea0)(args.r);
}
}   // namespace f4m_1422316d0

// @f4 0x142231740
namespace f4m_142231740 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ThunkInfo;
struct TypeInfo;
class Value;

class VM {
public:
    bool IsException() const { return HandleException; }

    uint8_t pad00[0xA8];
    bool HandleException;
};

namespace Instances {
namespace fl_geom {
class Point;
}

namespace fl_display {
struct DisplayObjectBaseA {
    int a;
};
struct DisplayObjectBaseB {
    int b;
};
class DisplayObjectContainer : public DisplayObjectBaseA, public DisplayObjectBaseB {
};
}  // namespace fl_display
}  // namespace Instances

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* self);
extern "C" const Scaleform::GFx::AS3::TypeInfo DAT_142f09120;
extern "C" void (Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::*DAT_14657ffc0)(
    bool&,
    Scaleform::GFx::AS3::Instances::fl_geom::Point*);

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kBoolean = 1,
        kThunk = 9
    };

    struct Extra {
        void* pWeakProxy;
    };

    union VU {
        VU() {}
        explicit VU(bool v) : VBool(v) {}

        bool VBool;
        void* VObj;
        uint64_t raw[2];
    };

    Value() : Flags(0) { Bonus.pWeakProxy = 0; }

    ~Value() {
        if (GetKind() > kThunk) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                FUN_1420c6890(this);
            }
        }
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
    bool IsWeakRef() const { return ((Flags & 0x200) >> 9) != 0; }

    void SetBool(bool v) {
        Flags = (Flags & ~0x1F) | kBoolean;
        value = VU(v);
    }

    unsigned long Flags;
    Extra Bonus;
    VU value;

private:
    void ReleaseWeakRef();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& v);
}

struct ConvertBoolResult {
    ConvertBoolResult(VM& vmRef, Value& resRef) : vm(vmRef), result(resRef), val(false) {}
    ~ConvertBoolResult() {
        if (!vm.IsException()) {
            result.SetBool(val);
        }
    }

    VM& vm;
    Value& result;
    bool val;
};

template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x142231740
template <>
void ThunkFunc1<
    Instances::fl_display::DisplayObjectContainer,
    8,
    bool,
    Instances::fl_geom::Point*>::Func(const ThunkInfo&,
                                      VM& vm,
                                      const Value& obj,
                                      Value& result,
                                      unsigned int argc,
                                      const Value* argv) {
    Instances::fl_display::DisplayObjectContainer* self =
        static_cast<Instances::fl_display::DisplayObjectContainer*>(obj.value.VObj);
    struct Args {
        ConvertBoolResult ret;
        Instances::fl_geom::Point* arg0;
    } args = {ConvertBoolResult(vm, result), 0};

    if (argc > 0) {
        Value tmp;
        Impl::CoerceInternal(vm, DAT_142f09120, tmp, argv[0]);
        args.arg0 = static_cast<Instances::fl_geom::Point*>(tmp.value.VObj);
    }

    if (!vm.IsException()) {
        (self->*DAT_14657ffc0)(args.ret.val, args.arg0);
    }
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142231740

// @f4 0x1422319d0
namespace f4m_1422319d0 {
// Scaleform GFx AS3 method thunk: coerces the first argument to an object of the parameter's class and,
// unless that raised an exception, calls the native method, which writes the result value itself.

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

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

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
    void* GetObject() const { return value; }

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
    void* value;
    void* value2;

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

// Converted arguments of a one-argument native method that writes its result value directly.
template <class T, const TypeInfo& TI>
struct UnboxArgV1Object
{
    UnboxArgV1Object(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(0)
    {
        if (argc > 0)
        {
            Value v;
            Impl::CoerceInternal(vm, TI, v, argv[0]);
            a0 = static_cast<T*>(v.GetObject());
        }
    }

    VM& _vm;
    Value& Result;
    T* a0;
};

// The native-method thunk for method N of T, returning R and taking A0.
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_media { 
class SoundTransform : public AS3::Object
{
};
}}

namespace Instances { namespace fl_display { 
class Sprite : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern const TypeInfo DAT_142f068c0;
extern void (Instances::fl_display::Sprite::*DAT_1465807e0)(Value& result, Instances::fl_media::SoundTransform* a0);

// src: PC_PDB_2019 0x1422319d0
template <>
void ThunkFunc1<Instances::fl_display::Sprite, 7, const Value, Instances::fl_media::SoundTransform*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_display::Sprite* obj = static_cast<Instances::fl_display::Sprite*>(_this.GetObject());
    UnboxArgV1Object<Instances::fl_media::SoundTransform, DAT_142f068c0> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*DAT_1465807e0)(args.Result, args.a0);
}
}   // namespace f4m_1422319d0

// @f4 0x142231a80
namespace f4m_142231a80 {
struct VU_142231a80 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_142231a80(uint32_t u) : VUInt(u) {}
};

struct Value_142231a80 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_142231a80 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe3U) | 3U;
        value = VU_142231a80(u);
    }
};

struct VM_142231a80 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_142231a80 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_142231a80 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_142231a80 DAT_1465803a0;

struct UnboxResult_142231a80 {
    VM_142231a80* vm;
    Value_142231a80* result;
    uint32_t val;
    UnboxResult_142231a80(VM_142231a80& v, Value_142231a80& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_142231a80() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x142231a80
void FUN_142231a80(
    const void*,
    VM_142231a80& vm,
    const ThunkInfo_142231a80& ti,
    Value_142231a80& result
) {
    UnboxResult_142231a80 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + DAT_1465803a0.adj;
    DAT_1465803a0.fn(self, ur.val);
}
}   // namespace f4m_142231a80

// @f4 0x142231af0
namespace f4m_142231af0 {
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
class SimpleButton : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::SimpleButton::*DAT_146580670)(SPtr<Instances::fl_display::DisplayObject>& result);

// src: PC_PDB_2019 0x142231af0
template <>
void ThunkFunc0<Instances::fl_display::SimpleButton, 0, SPtr<Instances::fl_display::DisplayObject> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::SimpleButton* obj = static_cast<Instances::fl_display::SimpleButton*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_display::DisplayObject> args(vm, result);
    (obj->*DAT_146580670)(args.r);
}
}   // namespace f4m_142231af0

// @f4 0x142231ba0
namespace f4m_142231ba0 {
struct VU_142231ba0 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_142231ba0(uint32_t u) : VUInt(u) {}
};

struct Value_142231ba0 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_142231ba0 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe3U) | 3U;
        value = VU_142231ba0(u);
    }
};

struct VM_142231ba0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_142231ba0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_142231ba0 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_142231ba0 DAT_146580920;

struct UnboxResult_142231ba0 {
    VM_142231ba0* vm;
    Value_142231ba0* result;
    uint32_t val;
    UnboxResult_142231ba0(VM_142231ba0& v, Value_142231ba0& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_142231ba0() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x142231ba0
void FUN_142231ba0(
    const void*,
    VM_142231ba0& vm,
    const ThunkInfo_142231ba0& ti,
    Value_142231ba0& result
) {
    UnboxResult_142231ba0 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + DAT_146580920.adj;
    DAT_146580920.fn(self, ur.val);
}
}   // namespace f4m_142231ba0

// @f4 0x142231e90
namespace f4m_142231e90 {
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
class DisplayObject : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::DisplayObject::*DAT_14657fc20)(SPtr<Instances::fl_display::LoaderInfo>& result);

// src: PC_PDB_2019 0x142231e90
template <>
void ThunkFunc0<Instances::fl_display::DisplayObject, 12, SPtr<Instances::fl_display::LoaderInfo> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::DisplayObject* obj = static_cast<Instances::fl_display::DisplayObject*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_display::LoaderInfo> args(vm, result);
    (obj->*DAT_14657fc20)(args.r);
}
}   // namespace f4m_142231e90

// @f4 0x142231f40
namespace f4m_142231f40 {
// src: PC_PDB_2019 0x142231f40
// AS3 ThunkFunc1 wrapper for DisplayObjectContainer method returning bool and taking DisplayObject*.

extern bool (*DAT_14657ffd0)(void* self, bool* out, void* a0);
extern int DAT_14657ffd8;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            struct ThunkInfo
            {
                uint64_t fields[6];
            };

            class VM
            {
            public:
                uint8_t pad00[0xa8];
                bool HandleException;
            };

            struct TypeInfo
            {
                uint8_t pad;
            };

            extern TypeInfo DAT_142ed8680;

            class Value
            {
            public:
                enum KindType
                {
                    kBoolean = 1,
                    kNamespace = 9
                };

                union VU
                {
                    VU() {}
                    explicit VU(bool b) : BValue(b) {}
                    bool BValue;
                    void* VObj[2];
                };

                Value() : Flags(0), Bonus(0) {}

                ~Value()
                {
                    if (IsRefCounted())
                        Release();
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsRefCounted() const { return GetKind() > kNamespace; }
                bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

                void SetBool(bool b)
                {
                    Flags = (Flags & 0xffffffe1u) | kBoolean;
                    value = VU(b);
                }

                void Release()
                {
                    if (IsWeakRef())
                        ReleaseWeakRef();
                    else
                        FUN_1420c6890();
                }

                void FUN_1420c6890();

                unsigned long Flags;
                void* Bonus;
                VU value;

            private:
                void ReleaseWeakRef();
            };

            namespace Impl
            {
                void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
            }

            namespace Instances
            {
                namespace fl_display
                {
                    class DisplayObjectContainer;
                    class DisplayObject;
                }
            }

            template <class Obj, int N, class R, class A0>
            struct ThunkFunc1
            {
                static void Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
            };

            struct UnboxArgV1
            {
                UnboxArgV1(VM& v, Value& res, unsigned argc, const Value* argv)
                    : vm(&v), result(&res), r(false), a0(0)
                {
                    if (argc > 0)
                    {
                        Value t;
                        Impl::CoerceInternal(v, DAT_142ed8680, t, argv[0]);
                        a0 = t.value.VObj[0];
                    }
                }

                ~UnboxArgV1()
                {
                    if (!vm->HandleException)
                        result->SetBool(r);
                }

                VM* vm;
                Value* result;
                bool r;
                void* a0;
            };

            template <>
            void ThunkFunc1<Instances::fl_display::DisplayObjectContainer, 9, bool, Instances::fl_display::DisplayObject*>::Func(
                const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv)
            {
                (void)unused;
                void* self = obj.value.VObj[0];
                UnboxArgV1 args(vm, result, argc, argv);
                if (!vm.HandleException)
                    DAT_14657ffd0(static_cast<char*>(self) + DAT_14657ffd8, &args.r, args.a0);
            }
        }
    }
}
}   // namespace f4m_142231f40
