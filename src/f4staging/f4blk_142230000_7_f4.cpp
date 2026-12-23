// src/f4staging/f4blk_142230000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422371b0
namespace f4m_1422371b0 {
struct CheckResult_1422371b0 { bool result; };
struct Value_1422371b0;
struct VM_1422371b0;
extern CheckResult_1422371b0* FUN_142088350(const Value_1422371b0* val, CheckResult_1422371b0* cr, uint32_t& out);
extern void FUN_1420852c0(VM_1422371b0* vm, const void* ti, Value_1422371b0* dst, const Value_1422371b0* src);
extern uint8_t DAT_142f09120[];
extern const Value_1422371b0& FUN_1420ae1d0();
extern void FUN_14207db50(const Value_1422371b0* v);
extern void FUN_14207dae0(const Value_1422371b0* v);
extern void FUN_1420c6b30(Value_1422371b0* val);
extern void FUN_1420c6890(Value_1422371b0* val);

struct VU_1422371b0 {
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
    __forceinline VU_1422371b0() {}
__forceinline VU_1422371b0(bool v) : vbool(v) {}
};

struct Value_1422371b0 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_1422371b0 value;
    __forceinline Value_1422371b0() : flags(0), bonus(0) {}
    __forceinline bool IsWeakRef() const { return (flags & 0x200u) == 0x200u; }
    __forceinline Value_1422371b0(const Value_1422371b0& o)
        : flags(o.flags), bonus(o.bonus), value(o.value) {
        if ((int)(o.flags & 0x1Fu) > 9) {
            if (o.IsWeakRef()) {
                FUN_14207db50(&o);
            } else {
                FUN_14207dae0(&o);
            }
        }
    }
    __forceinline ~Value_1422371b0() {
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
        value = VU_1422371b0(v);
    }
};

struct VM_1422371b0 {
    uint8_t unk00[0xA8];
    bool handleException;
};
struct DefArgs_1422371b0 {
    void* d1;
    uint32_t d2;
    Value_1422371b0 d3;
    void* d4;
    uint32_t d5;
    __forceinline DefArgs_1422371b0(void* p1, uint32_t p2, const Value_1422371b0& p3, void* p4, uint32_t p5) : d1(p1), d2(p2), d3(p3), d4(p4), d5(p5) {}
};

struct BaseA_1422371b0 { uint64_t a; };
struct BaseB_1422371b0 { uint64_t b; };
struct Target_1422371b0 : BaseA_1422371b0, BaseB_1422371b0 {};

typedef void (Target_1422371b0::*MethodPtr_1422371b0)(bool&, void*, uint32_t, const Value_1422371b0&, void*, uint32_t);
extern MethodPtr_1422371b0 DAT_14657fa70;

struct UnboxBase_1422371b0 {
    VM_1422371b0* vm; Value_1422371b0* result; bool r;
    __forceinline UnboxBase_1422371b0(VM_1422371b0& v, Value_1422371b0& res) : vm(&v), result(&res), r(false) {}
    __forceinline ~UnboxBase_1422371b0() { if (!vm->handleException) { result->AssignUnsafe(r); } }
};
struct UnboxArgV1_1422371b0 : UnboxBase_1422371b0 {
    void* a1;

    __forceinline UnboxArgV1_1422371b0(VM_1422371b0& v, Value_1422371b0& res, uint32_t argc, const Value_1422371b0* argv, const DefArgs_1422371b0& defs)
        : UnboxBase_1422371b0(v, res), a1(defs.d1) {
        if (argc > 0) {
            Value_1422371b0 tmp;
            FUN_1420852c0(&v, DAT_142f09120, &tmp, &argv[0]);
            a1 = tmp.value.vptr.p1;
        }
    }
};
struct UnboxArgV2_1422371b0 : UnboxArgV1_1422371b0 {
    uint32_t a2;

    __forceinline UnboxArgV2_1422371b0(VM_1422371b0& v, Value_1422371b0& res, uint32_t argc, const Value_1422371b0* argv, const DefArgs_1422371b0& defs)
        : UnboxArgV1_1422371b0(v, res, argc, argv, defs), a2(defs.d2) {
        if (!v.handleException && argc > 1) {
            CheckResult_1422371b0 cr; FUN_142088350(&argv[1], &cr, a2);
        }
    }
};
struct UnboxArgV3_1422371b0 : UnboxArgV2_1422371b0 {
    const Value_1422371b0* a3;

    __forceinline UnboxArgV3_1422371b0(VM_1422371b0& v, Value_1422371b0& res, uint32_t argc, const Value_1422371b0* argv, const DefArgs_1422371b0& defs)
        : UnboxArgV2_1422371b0(v, res, argc, argv, defs), a3(argc > 2 ? &argv[2] : &defs.d3) {
    }
};
struct UnboxArgV4_1422371b0 : UnboxArgV3_1422371b0 {
    void* a4;

    __forceinline UnboxArgV4_1422371b0(VM_1422371b0& v, Value_1422371b0& res, uint32_t argc, const Value_1422371b0* argv, const DefArgs_1422371b0& defs)
        : UnboxArgV3_1422371b0(v, res, argc, argv, defs), a4(defs.d4) {
        if (!v.handleException && argc > 3) {
            Value_1422371b0 tmp;
            FUN_1420852c0(&v, DAT_142f09120, &tmp, &argv[3]);
            a4 = tmp.value.vptr.p1;
        }
    }
};
struct UnboxArgV5_1422371b0 : UnboxArgV4_1422371b0 {
    uint32_t a5;

    __forceinline UnboxArgV5_1422371b0(VM_1422371b0& v, Value_1422371b0& res, uint32_t argc, const Value_1422371b0* argv, const DefArgs_1422371b0& defs)
        : UnboxArgV4_1422371b0(v, res, argc, argv, defs), a5(defs.d5) {
        if (!v.handleException && argc > 4) {
            CheckResult_1422371b0 cr; FUN_142088350(&argv[4], &cr, a5);
        }
    }
};

struct ThunkInfo_1422371b0 {};

struct ThunkFunc5_1422371b0 {
    static void Func(const ThunkInfo_1422371b0& ti, VM_1422371b0& vm, const Value_1422371b0& _this, Value_1422371b0& result, uint32_t argc, const Value_1422371b0* argv);
};

// src: PC_PDB_2019 0x1422371b0
void ThunkFunc5_1422371b0::Func(const ThunkInfo_1422371b0& ti, VM_1422371b0& vm, const Value_1422371b0& _this, Value_1422371b0& result, uint32_t argc, const Value_1422371b0* argv) {
    Target_1422371b0* obj = (Target_1422371b0*)_this.value.vptr.p1;
    DefArgs_1422371b0 defs(0, 0u, Value_1422371b0(FUN_1420ae1d0()), 0, 1u);
    UnboxArgV5_1422371b0 args(vm, result, argc, argv, defs);
    if (!vm.handleException) {
        (obj->*DAT_14657fa70)(args.r, args.a1, args.a2, *args.a3, args.a4, args.a5);
    }
}
}   // namespace f4m_1422371b0

// @f4 0x1422374e0
namespace f4m_1422374e0 {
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

namespace Instances { namespace fl_display { 
class DisplayObject : public AS3::Object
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

extern const TypeInfo DAT_142ed8680;
extern void (Instances::fl_display::SimpleButton::*DAT_146580740)(Value& result, Instances::fl_display::DisplayObject* a0);

// src: PC_PDB_2019 0x1422374e0
template <>
void ThunkFunc1<Instances::fl_display::SimpleButton, 13, const Value, Instances::fl_display::DisplayObject*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_display::SimpleButton* obj = static_cast<Instances::fl_display::SimpleButton*>(_this.GetObject());
    UnboxArgV1Object<Instances::fl_display::DisplayObject, DAT_142ed8680> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*DAT_146580740)(args.Result, args.a0);
}
}   // namespace f4m_1422374e0

// @f4 0x142237700
namespace f4m_142237700 {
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

namespace Instances { namespace fl_display { 
class MovieClip : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::MovieClip::*DAT_146580530)(bool& result);

// src: PC_PDB_2019 0x142237700
template <>
void ThunkFunc0<Instances::fl_display::MovieClip, 5, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_display::MovieClip*>(_this.GetObject())->*DAT_146580530)(args.r);
}
}   // namespace f4m_142237700

// @f4 0x142237770
namespace f4m_142237770 {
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

namespace Instances { namespace fl_display { 
class LoaderInfo : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::LoaderInfo::*DAT_146580480)(bool& result);

// src: PC_PDB_2019 0x142237770
template <>
void ThunkFunc0<Instances::fl_display::LoaderInfo, 18, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_display::LoaderInfo*>(_this.GetObject())->*DAT_146580480)(args.r);
}
}   // namespace f4m_142237770

// @f4 0x1422377e0
namespace f4m_1422377e0 {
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

extern void (Instances::fl_display::DisplayObject::*DAT_14657fcf0)(double& result);

// src: PC_PDB_2019 0x1422377e0
template <>
void ThunkFunc0<Instances::fl_display::DisplayObject, 25, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_display::DisplayObject* obj = static_cast<Instances::fl_display::DisplayObject*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*DAT_14657fcf0)(args.r);
}
}   // namespace f4m_1422377e0

// @f4 0x142237a30
namespace f4m_142237a30 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			struct ThunkInfo;
			namespace Instances { namespace fl_display { class Stage; } }

			class VM
			{
			public:
				bool IsException() const { return HandleException; }

				uint8_t unk00[0xA8];
				bool HandleException;  // A8
			};

			class Value
			{
			public:
				union VU
				{
					VU() {}
					explicit VU(bool v) : VBool(v) {}
					bool VBool;
					struct { void* first; void* second; } VPair;
				};

				void SetBool(bool v)
				{
					Flags = (Flags & ~0x1Eu) | 1;
					value = VU(v);
				}

				uint32_t Flags;  // 00
				void* Bonus;     // 08
				VU value;        // 10
			};

			template <class R>
			class UnboxArgV0
			{
			public:
				UnboxArgV0(VM& a_vm, Value& a_result) : vm(a_vm), result(a_result), r(false) {}
				~UnboxArgV0()
				{
					if (!vm.IsException())
						result.SetBool(r);
				}

				VM& vm;          // 00
				Value& result;   // 08
				R r;             // 10
			};

			template <class T, size_t N, class R>
			struct ThunkFunc0
			{
				static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* args);
			};
		}
	}
}

using namespace Scaleform::GFx::AS3;

extern int32_t DAT_146580a08;
extern void (*DAT_146580a00)(void* self, bool* result);

// src: PC_PDB_2019 0x142237a30
template <>
void ThunkFunc0<Instances::fl_display::Stage, 27, bool>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*)
{
	char* self = static_cast<char*>(obj.value.VPair.first);
	UnboxArgV0<bool> args(vm, result);
	DAT_146580a00(self + DAT_146580a08, &args.r);
}
}   // namespace f4m_142237a30

// @f4 0x142237aa0
namespace f4m_142237aa0 {
struct AS3Value_142237aa0;
struct AS3Obj_142237aa0;

extern "C" {
void FUN_1420c6b30(AS3Value_142237aa0* v);
void FUN_1420c6890(AS3Value_142237aa0* v);
void FUN_1420852c0(void* vm, const void* typeInfo, AS3Value_142237aa0* outVal, const AS3Value_142237aa0* srcVal);
void FUN_142081560(AS3Value_142237aa0* val, AS3Obj_142237aa0* obj);
void FUN_1420c6790(const AS3Obj_142237aa0* obj);
extern uint8_t DAT_142f09060;
}

struct AS3Obj_142237aa0 {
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

struct SPtr_142237aa0 {
    AS3Obj_142237aa0* pObject;

    SPtr_142237aa0() : pObject(0) {}
    SPtr_142237aa0(const SPtr_142237aa0& other) : pObject(other.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    ~SPtr_142237aa0() {
        if (pObject) {
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<AS3Obj_142237aa0*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct AS3Value_142237aa0 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    AS3Value_142237aa0() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    ~AS3Value_142237aa0();
};

AS3Value_142237aa0::~AS3Value_142237aa0() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            FUN_1420c6b30(this);
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_142237aa0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_142237aa0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_142237aa0 {
    void (*fn)(void*, SPtr_142237aa0&, AS3Obj_142237aa0*);
    int32_t adj;
};

extern "C" MemberFnPtr_142237aa0 DAT_14657fa80;

static inline void AssignSPtr_142237aa0(AS3Value_142237aa0* result, SPtr_142237aa0 p) {
    FUN_142081560(result, p.pObject);
}

struct UnboxArgV0_142237aa0 {
    VM_142237aa0* vm;
    AS3Value_142237aa0* result;
    SPtr_142237aa0 arg;

    UnboxArgV0_142237aa0(VM_142237aa0& v, AS3Value_142237aa0& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_142237aa0() {
        if (!vm->ExceptionThrown) {
            AS3Value_142237aa0* r = result;
            AssignSPtr_142237aa0(r, arg);
        }
    }
};

struct UnboxArgV1_142237aa0 : public UnboxArgV0_142237aa0 {
    AS3Obj_142237aa0* v1;

    UnboxArgV1_142237aa0(VM_142237aa0& vm, AS3Value_142237aa0& r, uint32_t argc, const AS3Value_142237aa0* argv)
        : UnboxArgV0_142237aa0(vm, r), v1(0) {
        if (argc > 0) {
            AS3Value_142237aa0 conv;
            FUN_1420852c0(&vm, &DAT_142f09060, &conv, &argv[0]);
            v1 = reinterpret_cast<AS3Obj_142237aa0*>(conv.ValLo);
        }
    }
};

// src: PC_PDB_2019 0x142237aa0
void FUN_142237aa0(
    const void*,
    VM_142237aa0& vm,
    const ThunkInfo_142237aa0& ti,
    AS3Value_142237aa0& result,
    uint32_t argc,
    const AS3Value_142237aa0* argv
) {
    void* obj = ti.obj;
    UnboxArgV1_142237aa0 args(vm, result, argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657fa80.adj;
        DAT_14657fa80.fn(self, args.arg, args.v1);
    }
}
}   // namespace f4m_142237aa0

// @f4 0x142237be0
namespace f4m_142237be0 {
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

namespace Instances { namespace fl_display { 
class SimpleButton : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::SimpleButton::*DAT_146580750)(bool& result);

// src: PC_PDB_2019 0x142237be0
template <>
void ThunkFunc0<Instances::fl_display::SimpleButton, 14, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_display::SimpleButton*>(_this.GetObject())->*DAT_146580750)(args.r);
}
}   // namespace f4m_142237be0

// @f4 0x142237d80
namespace f4m_142237d80 {
struct ClassTraits_142232750;
struct Class_142232750;
struct InstanceTraits_142232750;
struct Machine_142232750;

// Memory heap: allocation is the eleventh virtual function.
struct Heap_142237d80
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* unk50(size_t size, const void* info);
};

struct Machine_142237d80
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_142237d80* heap;
};

struct ClassTraits_142237d80;
struct InstanceTraits_142237d80;
struct Class_142237d80;

extern const char DAT_142ed7f60;
extern const char DAT_142edcad0;
extern const char DAT_142edca50;
void FUN_142166e80(ClassTraits_142232750*, Machine_142232750*, const void*);
void FUN_142166ee0(InstanceTraits_142232750*, Machine_142232750*, const void*);
void FUN_14205f840(Class_142232750*, ClassTraits_142232750*);
void FUN_1420cfe40(ClassTraits_142232750*, InstanceTraits_142232750*);

// Class traits of this class: the base traits with its own vtable.
struct ClassTraits_142237d80
{
    const void* vtable;
    uint8_t unk08[0xc8];

    ClassTraits_142237d80(Machine_142237d80* machine)
    {
        FUN_142166e80(reinterpret_cast<ClassTraits_142232750*>(this), reinterpret_cast<Machine_142232750*>(machine), &DAT_142ed7f60);
        vtable = &DAT_142edcad0;
    }

    static void* operator new(size_t size, Heap_142237d80* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_142237d80*) {}
};

// Instance traits of this class.
struct InstanceTraits_142237d80
{
    const void* vtable;
    uint8_t unk08[0xe8];

    InstanceTraits_142237d80(Machine_142237d80* machine)
    {
        FUN_142166ee0(reinterpret_cast<InstanceTraits_142232750*>(this), reinterpret_cast<Machine_142232750*>(machine), &DAT_142ed7f60);
        vtable = &DAT_142edca50;
    }

    static void* operator new(size_t size, Heap_142237d80* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_142237d80*) {}
};

// The class object itself, built by its out-of-line constructor.
struct Class_142237d80
{
    const void* vtable;
    uint8_t unk08[0x48];

    Class_142237d80(ClassTraits_142237d80* classTraits) { FUN_14205f840(reinterpret_cast<Class_142232750*>(this), reinterpret_cast<ClassTraits_142232750*>(classTraits)); }

    static void* operator new(size_t size, Heap_142237d80* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_142237d80*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_142237d80
{
    ClassTraits_142237d80* pointer;

    explicit TraitsPointer_142237d80(ClassTraits_142237d80* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_142237d80 FUN_142237d80(Machine_142237d80* machine)
{
    Heap_142237d80* heap = machine->heap;

    TraitsPointer_142237d80 classTraits(new (heap) ClassTraits_142237d80(machine));

    InstanceTraits_142237d80* instanceTraits = new (heap) InstanceTraits_142237d80(machine);
    FUN_1420cfe40(reinterpret_cast<ClassTraits_142232750*>(classTraits.pointer), reinterpret_cast<InstanceTraits_142232750*>(instanceTraits));

    new (heap) Class_142237d80(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_142237d80

// @f4 0x142237ec0
namespace f4m_142237ec0 {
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

namespace Instances { namespace fl_events { 
class EventDispatcher : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_display { 
class LoaderInfo : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::LoaderInfo::*DAT_146580490)(SPtr<Instances::fl_events::EventDispatcher>& result);

// src: PC_PDB_2019 0x142237ec0
template <>
void ThunkFunc0<Instances::fl_display::LoaderInfo, 19, SPtr<Instances::fl_events::EventDispatcher> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::LoaderInfo* obj = static_cast<Instances::fl_display::LoaderInfo*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_events::EventDispatcher> args(vm, result);
    (obj->*DAT_146580490)(args.r);
}
}   // namespace f4m_142237ec0
