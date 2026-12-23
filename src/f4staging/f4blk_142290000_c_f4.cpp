// src/f4staging/f4blk_142290000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14229c0f0
namespace f4m_14229c0f0 {
namespace Scaleform
{
	namespace GFx
	{
		double FUN_1421ae900();  // NumberUtil::POSITIVE_INFINITY

		namespace AS3
		{
			struct ThunkInfo;
			namespace Instances { namespace fl_utils { class ByteArray; } }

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
					explicit VU(double v) : VNumber(v) {}
					double VNumber;
					struct { void* first; void* second; } VPair;
				};

				void SetNumber(double v)
				{
					Flags = (Flags & ~0x1Bu) | 4;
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
				UnboxArgV0(VM& a_vm, Value& a_result) : vm(a_vm), result(a_result), r(FUN_1421ae900()) {}
				~UnboxArgV0()
				{
					if (!vm.IsException())
						result.SetNumber(r);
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

extern int32_t DAT_146580cb8;
extern void (*DAT_146580cb0)(void* self, double* result);

// src: PC_PDB_2019 0x14229c0f0
template <>
void ThunkFunc0<Instances::fl_utils::ByteArray, 16, double>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*)
{
	char* self = static_cast<char*>(obj.value.VPair.first);
	UnboxArgV0<double> args(vm, result);
	DAT_146580cb0(self + DAT_146580cb8, &args.r);
}
}   // namespace f4m_14229c0f0

// @f4 0x14229c240
namespace f4m_14229c240 {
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

namespace Instances { namespace fl_utils { 
class ByteArray : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::ByteArray::*DAT_146580cc0)(double& result);

// src: PC_PDB_2019 0x14229c240
template <>
void ThunkFunc0<Instances::fl_utils::ByteArray, 17, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_utils::ByteArray* obj = static_cast<Instances::fl_utils::ByteArray*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*DAT_146580cc0)(args.r);
}
}   // namespace f4m_14229c240

// @f4 0x14229c2b0
namespace f4m_14229c2b0 {
struct VU_14229c2b0 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_14229c2b0(uint32_t u) : VUInt(u) {}
};

struct Value_14229c2b0 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_14229c2b0 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe2U) | 2U;
        value = VU_14229c2b0(u);
    }
};

struct VM_14229c2b0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_14229c2b0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_14229c2b0 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_14229c2b0 DAT_146580cd0;

struct UnboxResult_14229c2b0 {
    VM_14229c2b0* vm;
    Value_14229c2b0* result;
    uint32_t val;
    UnboxResult_14229c2b0(VM_14229c2b0& v, Value_14229c2b0& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_14229c2b0() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x14229c2b0
void FUN_14229c2b0(
    const void*,
    VM_14229c2b0& vm,
    const ThunkInfo_14229c2b0& ti,
    Value_14229c2b0& result
) {
    UnboxResult_14229c2b0 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + DAT_146580cd0.adj;
    DAT_146580cd0.fn(self, ur.val);
}
}   // namespace f4m_14229c2b0

// @f4 0x14229c320
namespace f4m_14229c320 {
struct ASStringNode_14229c320;
struct ASString_14229c320;
struct Value_14229c320;
struct CheckResult_14229c320 { bool result; };

extern void FUN_1421aca00(ASStringNode_14229c320* node);
extern CheckResult_14229c320* FUN_142088350(const Value_14229c320* val, CheckResult_14229c320* cr, uint32_t& out);
extern CheckResult_14229c320* FUN_142087920(const Value_14229c320* val, CheckResult_14229c320* cr, ASString_14229c320& out);
extern void FUN_142081480(Value_14229c320* val, const ASString_14229c320& s);

struct ASStringManager_14229c320;
struct ASStringNode_14229c320 {
    uint64_t unk00;
    ASStringManager_14229c320* pManager;
    uint64_t unk10;
    uint32_t refCount;
};

struct ASStringManager_14229c320 {
    uint8_t unk00[0x40];
    ASStringNode_14229c320 emptyNode;
    uint8_t unk60[0x08];
    ASStringNode_14229c320 nullNode;
};

struct ASString_14229c320 {
    ASStringNode_14229c320* pNode;

    __forceinline ASString_14229c320(ASStringNode_14229c320* n) : pNode(n) {
        if (++pNode->refCount == 0) {
            FUN_1421aca00(pNode);
        }
    }
    __forceinline ASString_14229c320(ASStringNode_14229c320* n, int) : pNode(n) {
        ++pNode->refCount;
    }
    __forceinline ASString_14229c320(const ASString_14229c320& o) : pNode(o.pNode) {
        ++pNode->refCount;
    }
    __forceinline ~ASString_14229c320() {
        ASStringNode_14229c320* n = pNode;
        if (--n->refCount == 0) {
            FUN_1421aca00(n);
        }
    }
    __forceinline void SetNull() {
        ASStringNode_14229c320* nn = &pNode->pManager->nullNode;
        ++nn->refCount;
        ASStringNode_14229c320* old = pNode;
        if (--old->refCount == 0) {
            FUN_1421aca00(old);
        }
        pNode = nn;
    }
};

struct VU_14229c320 {
    union {
        void* p1;
        struct { void* a; void* b; } vptr;
    };
};

struct Value_14229c320 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_14229c320 value;
};

struct StringMgrHolder_14229c320 {
    uint8_t unk00[0x208];
    ASStringManager_14229c320* stringMgr;
};

struct VM_14229c320 {
    uint8_t unk00[0x10];
    StringMgrHolder_14229c320* strHolder;
    uint8_t unk18[0x90];
    bool handleException;
};

struct BaseA_14229c320 { uint64_t a; };
struct BaseB_14229c320 { uint64_t b; };
struct Target_14229c320 : BaseA_14229c320, BaseB_14229c320 {};

typedef void (Target_14229c320::*MethodPtr_14229c320)(ASString_14229c320&, uint32_t, const ASString_14229c320&);
extern MethodPtr_14229c320 DAT_146580ce0;

struct UnboxBase_14229c320 {
    VM_14229c320* vm;
    Value_14229c320* result;
    ASString_14229c320 r;

    __forceinline UnboxBase_14229c320(VM_14229c320& v, Value_14229c320& res)
        : vm(&v), result(&res), r(&vm->strHolder->stringMgr->emptyNode, 0) {}
    __forceinline ~UnboxBase_14229c320() {
        if (!vm->handleException) {
            FUN_142081480(result, r);
        }
    }
};

struct UnboxArgV1_14229c320 : UnboxBase_14229c320 {
    uint32_t a1;

    __forceinline UnboxArgV1_14229c320(VM_14229c320& v, Value_14229c320& res, uint32_t argc, const Value_14229c320* argv, uint32_t d1)
        : UnboxBase_14229c320(v, res), a1(d1) {
        if (argc > 0) {
            CheckResult_14229c320 cr;
            FUN_142088350(&argv[0], &cr, a1);
        }
    }
};

struct UnboxArgV2_14229c320 : UnboxArgV1_14229c320 {
    ASString_14229c320 a2;

    __forceinline UnboxArgV2_14229c320(VM_14229c320& v, Value_14229c320& res, uint32_t argc, const Value_14229c320* argv, uint32_t d1, const ASString_14229c320& d2)
        : UnboxArgV1_14229c320(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            uint32_t kind = argv[1].flags & 0x1Fu;
            if ((((kind - 0xCu) <= 3u) || kind == 0xAu) && argv[1].value.p1 == 0) {
                a2.SetNull();
            } else {
                CheckResult_14229c320 cr;
                FUN_142087920(&argv[1], &cr, a2);
            }
        }
    }
};

struct ThunkInfo_14229c320 {};
struct ThunkFunc2_14229c320 {
    static void Func(const ThunkInfo_14229c320& ti, VM_14229c320& vm, const Value_14229c320& _this, Value_14229c320& result, uint32_t argc, const Value_14229c320* argv);
};

// src: PC_PDB_2019 0x14229c320
void ThunkFunc2_14229c320::Func(const ThunkInfo_14229c320& ti, VM_14229c320& vm, const Value_14229c320& _this, Value_14229c320& result, uint32_t argc, const Value_14229c320* argv) {
    Target_14229c320* obj = (Target_14229c320*)_this.value.p1;
    ASString_14229c320 def2(&vm.strHolder->stringMgr->emptyNode);
    UnboxArgV2_14229c320 args(vm, result, argc, argv, 0u, def2);
    if (!vm.handleException) {
        (obj->*DAT_146580ce0)(args.r, args.a1, args.a2);
    }
}
}   // namespace f4m_14229c320

// @f4 0x14229c5b0
namespace f4m_14229c5b0 {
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
    enum { kKindMask = 0x1f, kBoolean = 1, kInt = 2, kUInt = 3 };
    union V {
        V() {}
        V(bool v) { VB = v; }
        V(uint32_t v) { VU = v; }
        V(long v) { VI = v; }
        long VI;
        bool VB;
        uint32_t VU;
        struct { void* p1; void* p2; } VS;
    };
    void SetSInt32(long v) {
        Flags = (Flags & ~kKindMask) | kInt;
        value = V(v);
    }
    void SetBool(bool v) {
        Flags = (Flags & ~kKindMask) | kBoolean;
        value = V(v);
    }
    void* GetObject() const { return value.VS.p1; }
    void SetUInt32(uint32_t v) {
        Flags = (Flags & ~kKindMask) | kUInt;
        value = V(v);
    }
    uint32_t Flags;   // 00
    void* Bonus;      // 08
    V value;          // 10
};
namespace Instances { namespace fl_utils {
class ObjectBase { public: virtual ~ObjectBase(); };
class ArrayBase { public: virtual ~ArrayBase(); };
class ByteArray : public ObjectBase, public ArrayBase {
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
            result.SetSInt32(r);
    }
    VM& vm;
    Value& result;
    T r;
};
}}}

using namespace Scaleform::GFx::AS3;
extern void (Instances::fl_utils::ByteArray::*DAT_146580d00)(long& result);   // Method

// src: PC_PDB_2019 0x14229c5b0
template <>
void ThunkFunc0<Instances::fl_utils::ByteArray, 21, long>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*) {
    Instances::fl_utils::ByteArray* self = static_cast<Instances::fl_utils::ByteArray*>(obj.GetObject());
    UnboxArgV0<long> args(vm, result);
    (self->*DAT_146580d00)(args.r);
}
}   // namespace f4m_14229c5b0

// @f4 0x14229c620
namespace f4m_14229c620 {
struct VU_14229c620 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_14229c620(uint32_t u) : VUInt(u) {}
};

struct Value_14229c620 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_14229c620 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe3U) | 3U;
        value = VU_14229c620(u);
    }
};

struct VM_14229c620 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_14229c620 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_14229c620 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_14229c620 DAT_146580d10;

struct UnboxResult_14229c620 {
    VM_14229c620* vm;
    Value_14229c620* result;
    uint32_t val;
    UnboxResult_14229c620(VM_14229c620& v, Value_14229c620& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_14229c620() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x14229c620
void FUN_14229c620(
    const void*,
    VM_14229c620& vm,
    const ThunkInfo_14229c620& ti,
    Value_14229c620& result
) {
    UnboxResult_14229c620 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + DAT_146580d10.adj;
    DAT_146580d10.fn(self, ur.val);
}
}   // namespace f4m_14229c620

// @f4 0x14229c770
namespace f4m_14229c770 {
struct VU_14229c770 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_14229c770(uint32_t u) : VUInt(u) {}
};

struct Value_14229c770 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_14229c770 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe2U) | 2U;
        value = VU_14229c770(u);
    }
};

struct VM_14229c770 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_14229c770 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_14229c770 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_14229c770 DAT_146580f20;

struct UnboxResult_14229c770 {
    VM_14229c770* vm;
    Value_14229c770* result;
    uint32_t val;
    UnboxResult_14229c770(VM_14229c770& v, Value_14229c770& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_14229c770() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x14229c770
void FUN_14229c770(
    const void*,
    VM_14229c770& vm,
    const ThunkInfo_14229c770& ti,
    Value_14229c770& result
) {
    UnboxResult_14229c770 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + DAT_146580f20.adj;
    DAT_146580f20.fn(self, ur.val);
}
}   // namespace f4m_14229c770

// @f4 0x14229c7e0
namespace f4m_14229c7e0 {
struct VU_14229c7e0 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_14229c7e0(uint32_t u) : VUInt(u) {}
};

struct Value_14229c7e0 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_14229c7e0 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe3U) | 3U;
        value = VU_14229c7e0(u);
    }
};

struct VM_14229c7e0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_14229c7e0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_14229c7e0 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_14229c7e0 DAT_146580d20;

struct UnboxResult_14229c7e0 {
    VM_14229c7e0* vm;
    Value_14229c7e0* result;
    uint32_t val;
    UnboxResult_14229c7e0(VM_14229c7e0& v, Value_14229c7e0& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_14229c7e0() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x14229c7e0
void FUN_14229c7e0(
    const void*,
    VM_14229c7e0& vm,
    const ThunkInfo_14229c7e0& ti,
    Value_14229c7e0& result
) {
    UnboxResult_14229c7e0 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + DAT_146580d20.adj;
    DAT_146580d20.fn(self, ur.val);
}
}   // namespace f4m_14229c7e0

// @f4 0x14229c850
namespace f4m_14229c850 {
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

namespace Instances { namespace fl_utils { 
class Timer : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::Timer::*DAT_146580f30)(double& result);

// src: PC_PDB_2019 0x14229c850
template <>
void ThunkFunc0<Instances::fl_utils::Timer, 1, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_utils::Timer* obj = static_cast<Instances::fl_utils::Timer*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*DAT_146580f30)(args.r);
}
}   // namespace f4m_14229c850

// @f4 0x14229c8c0
namespace f4m_14229c8c0 {
struct VU_14229c8c0 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_14229c8c0(uint32_t u) : VUInt(u) {}
};

struct Value_14229c8c0 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_14229c8c0 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe3U) | 3U;
        value = VU_14229c8c0(u);
    }
};

struct VM_14229c8c0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_14229c8c0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_14229c8c0 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_14229c8c0 DAT_146580d30;

struct UnboxResult_14229c8c0 {
    VM_14229c8c0* vm;
    Value_14229c8c0* result;
    uint32_t val;
    UnboxResult_14229c8c0(VM_14229c8c0& v, Value_14229c8c0& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_14229c8c0() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x14229c8c0
void FUN_14229c8c0(
    const void*,
    VM_14229c8c0& vm,
    const ThunkInfo_14229c8c0& ti,
    Value_14229c8c0& result
) {
    UnboxResult_14229c8c0 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + DAT_146580d30.adj;
    DAT_146580d30.fn(self, ur.val);
}
}   // namespace f4m_14229c8c0

// @f4 0x14229c930
namespace f4m_14229c930 {
// Memory heap: allocation is the eleventh virtual function.
struct Heap_14229c930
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

struct Machine_14229c930
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_14229c930* heap;
};

struct ClassTraits_14229c930;
struct InstanceTraits_14229c930;
struct Class_14229c930;

extern const char DAT_142ee0980;
extern const char DAT_142ee2960;
extern const char DAT_142ee28e0;

void FUN_142216d90(ClassTraits_14229c930* self, Machine_14229c930* machine, const void* classInfo);
void FUN_142216df0(InstanceTraits_14229c930* self, Machine_14229c930* machine, const void* classInfo);
void FUN_14205f840(Class_14229c930* self, ClassTraits_14229c930* classTraits);
void FUN_1420cfe40(ClassTraits_14229c930* self, InstanceTraits_14229c930* instanceTraits);

// Class traits of this class: the base traits with its own vtable.
struct ClassTraits_14229c930
{
    const void* vtable;
    uint8_t unk08[0xc8];

    ClassTraits_14229c930(Machine_14229c930* machine)
    {
        FUN_142216d90(this, machine, &DAT_142ee0980);
        vtable = &DAT_142ee2960;
    }

    static void* operator new(size_t size, Heap_14229c930* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_14229c930*) {}
};

// Instance traits of this class.
struct InstanceTraits_14229c930
{
    const void* vtable;
    uint8_t unk08[0xe8];

    InstanceTraits_14229c930(Machine_14229c930* machine)
    {
        FUN_142216df0(this, machine, &DAT_142ee0980);
        vtable = &DAT_142ee28e0;
    }

    static void* operator new(size_t size, Heap_14229c930* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_14229c930*) {}
};

// The class object itself, built by its out-of-line constructor.
struct Class_14229c930
{
    const void* vtable;
    uint8_t unk08[0x48];

    Class_14229c930(ClassTraits_14229c930* classTraits) { FUN_14205f840(this, classTraits); }

    static void* operator new(size_t size, Heap_14229c930* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_14229c930*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_14229c930
{
    ClassTraits_14229c930* pointer;

    explicit TraitsPointer_14229c930(ClassTraits_14229c930* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_14229c930 FUN_14229c930(Machine_14229c930* machine)
{
    Heap_14229c930* heap = machine->heap;

    TraitsPointer_14229c930 classTraits(new (heap) ClassTraits_14229c930(machine));

    InstanceTraits_14229c930* instanceTraits = new (heap) InstanceTraits_14229c930(machine);
    FUN_1420cfe40(classTraits.pointer, instanceTraits);

    new (heap) Class_14229c930(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_14229c930

// @f4 0x14229caa0
namespace f4m_14229caa0 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a string through its out-parameter
// and, unless the call raised an exception, stores the string in the result value.

namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned RefCount;
};

class ASStringManager
{
public:
    void* vtable;
    unsigned char unk008[0x38];
    ASStringNode EmptyStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ASString(const ASString& other) : pNode(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;

class StringManager
{
public:
    ASString CreateEmptyString() { return ASString(&pStringManager->EmptyStringNode); }

    unsigned char unk000[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return exceptionRaised; }
    StringManager& GetStringManager() const { return *pStringManager; }

    void* vtable;
    void* unk008;
    StringManager* pStringManager;
    unsigned char unk018[0x90];
    bool exceptionRaised;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AssignUnsafe(const ASString& v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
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
struct UnboxArgV0String
{
    UnboxArgV0String(VM& vm, Value& result) : _vm(vm), Result(result), r(_vm.GetStringManager().CreateEmptyString()) {}
    ~UnboxArgV0String()
    {
        if (!_vm.IsException())
            Result.AssignUnsafe(r);
    }

    VM& _vm;
    Value& Result;
    ASString r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_utils { 
class ByteArray : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::ByteArray::*DAT_146580d40)(ASString& result);

// src: PC_PDB_2019 0x14229caa0
template <>
void ThunkFunc0<Instances::fl_utils::ByteArray, 25, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_utils::ByteArray* obj = static_cast<Instances::fl_utils::ByteArray*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*DAT_146580d40)(args.r);
}
}   // namespace f4m_14229caa0

// @f4 0x14229cb10
namespace f4m_14229cb10 {
struct VU_14229cb10 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_14229cb10(uint32_t u) : VUInt(u) {}
};

struct Value_14229cb10 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_14229cb10 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe2U) | 2U;
        value = VU_14229cb10(u);
    }
};

struct VM_14229cb10 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_14229cb10 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_14229cb10 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_14229cb10 DAT_146580f50;

struct UnboxResult_14229cb10 {
    VM_14229cb10* vm;
    Value_14229cb10* result;
    uint32_t val;
    UnboxResult_14229cb10(VM_14229cb10& v, Value_14229cb10& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_14229cb10() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x14229cb10
void FUN_14229cb10(
    const void*,
    VM_14229cb10& vm,
    const ThunkInfo_14229cb10& ti,
    Value_14229cb10& result
) {
    UnboxResult_14229cb10 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + DAT_146580f50.adj;
    DAT_146580f50.fn(self, ur.val);
}
}   // namespace f4m_14229cb10

// @f4 0x14229cb80
namespace f4m_14229cb80 {
// src: PC_PDB_2019 0x14229cb80
// Scaleform AS3 thunk for ByteArray method 26 (a uint argument, returning a String): the result starts as the empty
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
    CheckResult Convert2UInt32(unsigned long& result) const;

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
class __multiple_inheritance ByteArray;
}
}

typedef void (Instances::fl_utils::ByteArray::*ByteArrayMethod14229cb80)(ASString& result, unsigned long a0);
extern ByteArrayMethod14229cb80 DAT_146580d50;   // the thunk's method pointer (code, this adjustment)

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
            argv[0].Convert2UInt32(a0);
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
void ThunkFunc1<Instances::fl_utils::ByteArray, 26, ASString, unsigned long>::Func(const ThunkInfo& ti, VM& vm,
                                                                             const Value& obj, Value& result,
                                                                             unsigned int argc, const Value* argv)
{
    Instances::fl_utils::ByteArray* self = reinterpret_cast<Instances::fl_utils::ByteArray*>(obj.GetObject());
    UnboxArgV1<ASString, unsigned long> args(vm, result, argc, argv, DefArgs1<unsigned long>(0));
    if (!vm.IsException())
        (self->*DAT_146580d50)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_14229cb80

// @f4 0x14229cd90
namespace f4m_14229cd90 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a string through its out-parameter
// and, unless the call raised an exception, stores the string in the result value.

namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned RefCount;
};

class ASStringManager
{
public:
    void* vtable;
    unsigned char unk008[0x38];
    ASStringNode EmptyStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ASString(const ASString& other) : pNode(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;

class StringManager
{
public:
    ASString CreateEmptyString() { return ASString(&pStringManager->EmptyStringNode); }

    unsigned char unk000[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return exceptionRaised; }
    StringManager& GetStringManager() const { return *pStringManager; }

    void* vtable;
    void* unk008;
    StringManager* pStringManager;
    unsigned char unk018[0x90];
    bool exceptionRaised;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AssignUnsafe(const ASString& v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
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
struct UnboxArgV0String
{
    UnboxArgV0String(VM& vm, Value& result) : _vm(vm), Result(result), r(_vm.GetStringManager().CreateEmptyString()) {}
    ~UnboxArgV0String()
    {
        if (!_vm.IsException())
            Result.AssignUnsafe(r);
    }

    VM& _vm;
    Value& Result;
    ASString r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_utils { 
class ByteArray : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::ByteArray::*DAT_146580d60)(ASString& result);

// src: PC_PDB_2019 0x14229cd90
template <>
void ThunkFunc0<Instances::fl_utils::ByteArray, 27, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_utils::ByteArray* obj = static_cast<Instances::fl_utils::ByteArray*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*DAT_146580d60)(args.r);
}
}   // namespace f4m_14229cd90

// @f4 0x14229ce00
namespace f4m_14229ce00 {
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

namespace Instances { namespace fl_utils { 
class Timer : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::Timer::*DAT_146580f70)(bool& result);

// src: PC_PDB_2019 0x14229ce00
template <>
void ThunkFunc0<Instances::fl_utils::Timer, 5, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_utils::Timer*>(_this.GetObject())->*DAT_146580f70)(args.r);
}
}   // namespace f4m_14229ce00
