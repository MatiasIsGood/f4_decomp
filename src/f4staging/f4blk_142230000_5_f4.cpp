// src/f4staging/f4blk_142230000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142235030
namespace f4m_142235030 {
struct AS3Value_142235030;
struct AS3Obj_142235030;

extern "C" {
void FUN_1420c6b30(AS3Value_142235030* v);
void FUN_1420c6890(AS3Value_142235030* v);
void FUN_1420852c0(void* vm, const void* typeInfo, AS3Value_142235030* outVal, const AS3Value_142235030* srcVal);
void FUN_142081560(AS3Value_142235030* val, AS3Obj_142235030* obj);
void FUN_1420c6790(const AS3Obj_142235030* obj);
extern uint8_t DAT_142f09120;
}

struct AS3Obj_142235030 {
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

struct SPtr_142235030 {
    AS3Obj_142235030* pObject;

    SPtr_142235030() : pObject(0) {}
    SPtr_142235030(const SPtr_142235030& other) : pObject(other.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    ~SPtr_142235030() {
        if (pObject) {
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<AS3Obj_142235030*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct AS3Value_142235030 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    AS3Value_142235030() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    ~AS3Value_142235030();
};

AS3Value_142235030::~AS3Value_142235030() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            FUN_1420c6b30(this);
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_142235030 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_142235030 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_142235030 {
    void (*fn)(void*, SPtr_142235030&, AS3Obj_142235030*);
    int32_t adj;
};

extern "C" MemberFnPtr_142235030 DAT_14657ff20;

static inline void AssignSPtr_142235030(AS3Value_142235030* result, SPtr_142235030 p) {
    FUN_142081560(result, p.pObject);
}

struct UnboxArgV0_142235030 {
    VM_142235030* vm;
    AS3Value_142235030* result;
    SPtr_142235030 arg;

    UnboxArgV0_142235030(VM_142235030& v, AS3Value_142235030& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_142235030() {
        if (!vm->ExceptionThrown) {
            AS3Value_142235030* r = result;
            AssignSPtr_142235030(r, arg);
        }
    }
};

struct UnboxArgV1_142235030 : public UnboxArgV0_142235030 {
    AS3Obj_142235030* v1;

    UnboxArgV1_142235030(VM_142235030& vm, AS3Value_142235030& r, uint32_t argc, const AS3Value_142235030* argv)
        : UnboxArgV0_142235030(vm, r), v1(0) {
        if (argc > 0) {
            AS3Value_142235030 conv;
            FUN_1420852c0(&vm, &DAT_142f09120, &conv, &argv[0]);
            v1 = reinterpret_cast<AS3Obj_142235030*>(conv.ValLo);
        }
    }
};

// src: PC_PDB_2019 0x142235030
void FUN_142235030(
    const void*,
    VM_142235030& vm,
    const ThunkInfo_142235030& ti,
    AS3Value_142235030& result,
    uint32_t argc,
    const AS3Value_142235030* argv
) {
    void* obj = ti.obj;
    UnboxArgV1_142235030 args(vm, result, argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657ff20.adj;
        DAT_14657ff20.fn(self, args.arg, args.v1);
    }
}
}   // namespace f4m_142235030

// @f4 0x142235220
namespace f4m_142235220 {
// src: PC_PDB_2019 0x142235220
// Scaleform AS3 thunk for BitmapData method 16 (int and int arguments, returns a uint): unboxes the arguments (defaults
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
namespace fl_display
{
class __multiple_inheritance BitmapData;
}
}

typedef void (Instances::fl_display::BitmapData::*BitmapDataMethod142235220)(unsigned long& result, long a0, long a1);
extern BitmapDataMethod142235220 DAT_14657fa30;   // the thunk's method pointer (code, this adjustment)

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
        kThisKind = 3,
        kKindMask = 0x1f
    };

    struct VU
    {
        unsigned long V1;
        void* V2;
    };

    Object* GetObject() const { return static_cast<Object*>(value.V2Obj); }
    CheckResult Convert2Int32(long& result) const;

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(unsigned long v)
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
            argv[0].Convert2Int32(a0);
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
            argv[1].Convert2Int32(a1);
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
void ThunkFunc2<Instances::fl_display::BitmapData, 16, unsigned long, long, long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                    Value& result, unsigned int argc,
                                                                    const Value* argv)
{
    Instances::fl_display::BitmapData* self = reinterpret_cast<Instances::fl_display::BitmapData*>(obj.GetObject());
    UnboxArgV2<unsigned long, long, long> args(
        vm, result, argc, argv,
        DefArgs2<long, long>(0, 0));
    if (!vm.IsException())
        (self->*DAT_14657fa30)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace f4m_142235220

// @f4 0x142235320
namespace f4m_142235320 {
struct ClassTraits_142232750;
struct Class_142232750;
struct InstanceTraits_142232750;
struct Machine_142232750;

// Memory heap: allocation is the eleventh virtual function.
struct Heap_142235320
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

struct Machine_142235320
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_142235320* heap;
};

struct ClassTraits_142235320;
struct InstanceTraits_142235320;
struct Class_142235320;

extern const char DAT_142ed6250;
extern const char DAT_142edd2c0;
extern const char DAT_142edd240;
void FUN_142166e80(ClassTraits_142232750*, Machine_142232750*, const void*);
void FUN_142166ee0(InstanceTraits_142232750*, Machine_142232750*, const void*);
void FUN_14205f840(Class_142232750*, ClassTraits_142232750*);
void FUN_1420cfe40(ClassTraits_142232750*, InstanceTraits_142232750*);

// Class traits of this class: the base traits with its own vtable.
struct ClassTraits_142235320
{
    const void* vtable;
    uint8_t unk08[0xc8];

    ClassTraits_142235320(Machine_142235320* machine)
    {
        FUN_142166e80(reinterpret_cast<ClassTraits_142232750*>(this), reinterpret_cast<Machine_142232750*>(machine), &DAT_142ed6250);
        vtable = &DAT_142edd2c0;
    }

    static void* operator new(size_t size, Heap_142235320* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_142235320*) {}
};

// Instance traits of this class.
struct InstanceTraits_142235320
{
    const void* vtable;
    uint8_t unk08[0xe8];

    InstanceTraits_142235320(Machine_142235320* machine)
    {
        FUN_142166ee0(reinterpret_cast<InstanceTraits_142232750*>(this), reinterpret_cast<Machine_142232750*>(machine), &DAT_142ed6250);
        vtable = &DAT_142edd240;
    }

    static void* operator new(size_t size, Heap_142235320* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_142235320*) {}
};

// The class object itself, built by its out-of-line constructor.
struct Class_142235320
{
    const void* vtable;
    uint8_t unk08[0x48];

    Class_142235320(ClassTraits_142235320* classTraits) { FUN_14205f840(reinterpret_cast<Class_142232750*>(this), reinterpret_cast<ClassTraits_142232750*>(classTraits)); }

    static void* operator new(size_t size, Heap_142235320* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_142235320*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_142235320
{
    ClassTraits_142235320* pointer;

    explicit TraitsPointer_142235320(ClassTraits_142235320* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_142235320 FUN_142235320(Machine_142235320* machine)
{
    Heap_142235320* heap = machine->heap;

    TraitsPointer_142235320 classTraits(new (heap) ClassTraits_142235320(machine));

    InstanceTraits_142235320* instanceTraits = new (heap) InstanceTraits_142235320(machine);
    FUN_1420cfe40(reinterpret_cast<ClassTraits_142232750*>(classTraits.pointer), reinterpret_cast<InstanceTraits_142232750*>(instanceTraits));

    new (heap) Class_142235320(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_142235320

// @f4 0x142235400
namespace f4m_142235400 {
struct VU_142235400 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_142235400(uint32_t u) : VUInt(u) {}
};

struct Value_142235400 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_142235400 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe2U) | 2U;
        value = VU_142235400(u);
    }
};

struct VM_142235400 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_142235400 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_142235400 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_142235400 DAT_1465804e0;

struct UnboxResult_142235400 {
    VM_142235400* vm;
    Value_142235400* result;
    uint32_t val;
    UnboxResult_142235400(VM_142235400& v, Value_142235400& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_142235400() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x142235400
void FUN_142235400(
    const void*,
    VM_142235400& vm,
    const ThunkInfo_142235400& ti,
    Value_142235400& result
) {
    UnboxResult_142235400 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + DAT_1465804e0.adj;
    DAT_1465804e0.fn(self, ur.val);
}
}   // namespace f4m_142235400

// @f4 0x142235470
namespace f4m_142235470 {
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

namespace Instances { namespace fl_display { 
class LoaderInfo : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::LoaderInfo::*DAT_146580430)(ASString& result);

// src: PC_PDB_2019 0x142235470
template <>
void ThunkFunc0<Instances::fl_display::LoaderInfo, 13, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_display::LoaderInfo* obj = static_cast<Instances::fl_display::LoaderInfo*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*DAT_146580430)(args.r);
}
}   // namespace f4m_142235470

// @f4 0x1422355d0
namespace f4m_1422355d0 {
struct AS3Value_1422355d0;

extern "C" {
void FUN_14207db50(const AS3Value_1422355d0* v);
void FUN_14207dae0(const AS3Value_1422355d0* v);
void FUN_1420c6b30(AS3Value_1422355d0* v);
void FUN_1420c6890(AS3Value_1422355d0* v);
const AS3Value_1422355d0& FUN_1420ae1d0();
}

struct VU_1422355d0 {
    uint64_t lo;
    uint64_t hi;
};

struct AS3Value_1422355d0 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422355d0 value;

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    AS3Value_1422355d0(const AS3Value_1422355d0& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        if (other.GetKind() > kVTableIndClosure) {
            if (other.IsWeakRef()) {
                FUN_14207db50(&other);
            } else {
                FUN_14207dae0(&other);
            }
        }
    }
    ~AS3Value_1422355d0();
};

AS3Value_1422355d0::~AS3Value_1422355d0() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            FUN_1420c6b30(this);
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_1422355d0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422355d0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422355d0 {
    void (*fn)(void*, AS3Value_1422355d0&, const AS3Value_1422355d0&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422355d0 DAT_14657fca0;

static inline AS3Value_1422355d0 GetDef_1422355d0() {
    return FUN_1420ae1d0();
}

static inline const AS3Value_1422355d0& PassRef_1422355d0(const AS3Value_1422355d0& v) {
    return v;
}

struct UnboxArgV0_1422355d0 {
    VM_1422355d0* vm;
    AS3Value_1422355d0* result;

    UnboxArgV0_1422355d0(VM_1422355d0& v, AS3Value_1422355d0& r) : vm(&v), result(&r) {}
};

struct UnboxArgV1_1422355d0 : public UnboxArgV0_1422355d0 {
    const AS3Value_1422355d0* v1;

    UnboxArgV1_1422355d0(VM_1422355d0& vm, AS3Value_1422355d0& r, uint32_t argc, const AS3Value_1422355d0* argv, const AS3Value_1422355d0& def)
        : UnboxArgV0_1422355d0(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x1422355d0
void FUN_1422355d0(
    const void*,
    VM_1422355d0& vm,
    const ThunkInfo_1422355d0& ti,
    AS3Value_1422355d0& result,
    uint32_t argc,
    const AS3Value_1422355d0* argv
) {
    void* obj = ti.obj;
    AS3Value_1422355d0 defVal(PassRef_1422355d0(GetDef_1422355d0()));
    UnboxArgV1_1422355d0 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657fca0.adj;
        DAT_14657fca0.fn(self, *args.result, *args.v1);
    }
}
}   // namespace f4m_1422355d0

// @f4 0x142235710
namespace f4m_142235710 {
// src: PC_PDB_2019 0x14218c4b0 (twin 0x142235710)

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

struct StringManager_142235710 {
    uint64_t f0[8];
    Scaleform::GFx::ASStringNode EmptyNode;
};
struct VMInner_142235710 {
    uint64_t f0[65];
    StringManager_142235710* StringMgr;
};
struct VM_142235710 {
    uint64_t f0[2];
    VMInner_142235710* Inner;
    uint64_t f18[18];
    bool ExceptionThrown;
};
struct ThunkInfo_142235710 {
    uint64_t f0[2];
    void* obj;
};
struct MemberFnPtr_142235710 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, const Scaleform::GFx::ASString&);
    int32_t adj;
};
extern "C" MemberFnPtr_142235710 DAT_1465809b0;

struct UnboxArg_142235710 {
    VM_142235710* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::ASString arg;

    UnboxArg_142235710(VM_142235710& v, Scaleform::GFx::AS3::Value& r, const Scaleform::GFx::ASString& def, uint32_t argc, const Scaleform::GFx::AS3::Value* argv)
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

struct ASStringEmpty_142235710 {
    Scaleform::GFx::ASStringNode* pNode;
    explicit ASStringEmpty_142235710(Scaleform::GFx::ASStringNode* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            pNode->ReleaseNode();
        }
    }
    ~ASStringEmpty_142235710() { pNode->Release(); }
};

void FUN_142235710(
    const void*,
    VM_142235710& vm,
    const ThunkInfo_142235710& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    ASStringEmpty_142235710 def(&vm.Inner->StringMgr->EmptyNode);
    UnboxArg_142235710 args(vm, result, *reinterpret_cast<const Scaleform::GFx::ASString*>(&def), argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_1465809b0.adj;
        DAT_1465809b0.fn(self, *args.result, args.arg);
    }
}
}   // namespace f4m_142235710

// @f4 0x142235810
namespace f4m_142235810 {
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
class SimpleButton : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern const TypeInfo DAT_142f068c0;
extern void (Instances::fl_display::SimpleButton::*DAT_146580700)(Value& result, Instances::fl_media::SoundTransform* a0);

// src: PC_PDB_2019 0x142235810
template <>
void ThunkFunc1<Instances::fl_display::SimpleButton, 9, const Value, Instances::fl_media::SoundTransform*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_display::SimpleButton* obj = static_cast<Instances::fl_display::SimpleButton*>(_this.GetObject());
    UnboxArgV1Object<Instances::fl_media::SoundTransform, DAT_142f068c0> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*DAT_146580700)(args.Result, args.a0);
}
}   // namespace f4m_142235810

// @f4 0x1422358c0
namespace f4m_1422358c0 {
struct AS3Value_1422358c0;
struct AS3Obj_1422358c0;

extern "C" {
void FUN_1420c6b30(AS3Value_1422358c0* v);
void FUN_1420c6890(AS3Value_1422358c0* v);
void FUN_1420852c0(void* vm, const void* typeInfo, AS3Value_1422358c0* outVal, const AS3Value_1422358c0* srcVal);
void FUN_142081560(AS3Value_1422358c0* val, AS3Obj_1422358c0* obj);
void FUN_1420c6790(const AS3Obj_1422358c0* obj);
extern uint8_t DAT_142f08db8;
}

struct AS3Obj_1422358c0 {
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

struct SPtr_1422358c0 {
    AS3Obj_1422358c0* pObject;

    SPtr_1422358c0() : pObject(0) {}
    SPtr_1422358c0(const SPtr_1422358c0& other) : pObject(other.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    ~SPtr_1422358c0() {
        if (pObject) {
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<AS3Obj_1422358c0*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct AS3Value_1422358c0 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    AS3Value_1422358c0() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    ~AS3Value_1422358c0();
};

AS3Value_1422358c0::~AS3Value_1422358c0() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            FUN_1420c6b30(this);
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_1422358c0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422358c0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422358c0 {
    void (*fn)(void*, SPtr_1422358c0&, AS3Obj_1422358c0*);
    int32_t adj;
};

extern "C" MemberFnPtr_1422358c0 DAT_14657ff30;

static inline void AssignSPtr_1422358c0(AS3Value_1422358c0* result, SPtr_1422358c0 p) {
    FUN_142081560(result, p.pObject);
}

struct UnboxArgV0_1422358c0 {
    VM_1422358c0* vm;
    AS3Value_1422358c0* result;
    SPtr_1422358c0 arg;

    UnboxArgV0_1422358c0(VM_1422358c0& v, AS3Value_1422358c0& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_1422358c0() {
        if (!vm->ExceptionThrown) {
            AS3Value_1422358c0* r = result;
            AssignSPtr_1422358c0(r, arg);
        }
    }
};

struct UnboxArgV1_1422358c0 : public UnboxArgV0_1422358c0 {
    AS3Obj_1422358c0* v1;

    UnboxArgV1_1422358c0(VM_1422358c0& vm, AS3Value_1422358c0& r, uint32_t argc, const AS3Value_1422358c0* argv)
        : UnboxArgV0_1422358c0(vm, r), v1(0) {
        if (argc > 0) {
            AS3Value_1422358c0 conv;
            FUN_1420852c0(&vm, &DAT_142f08db8, &conv, &argv[0]);
            v1 = reinterpret_cast<AS3Obj_1422358c0*>(conv.ValLo);
        }
    }
};

// src: PC_PDB_2019 0x1422358c0
void FUN_1422358c0(
    const void*,
    VM_1422358c0& vm,
    const ThunkInfo_1422358c0& ti,
    AS3Value_1422358c0& result,
    uint32_t argc,
    const AS3Value_1422358c0* argv
) {
    void* obj = ti.obj;
    UnboxArgV1_1422358c0 args(vm, result, argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657ff30.adj;
        DAT_14657ff30.fn(self, args.arg, args.v1);
    }
}
}   // namespace f4m_1422358c0

// @f4 0x142235a00
namespace f4m_142235a00 {
// src: PC_PDB_2019 0x142235a00
// Scaleform AS3 thunk for DisplayObjectContainer method 17 (a DisplayObject and a int argument, result written straight into the
// result value): coerces the first argument to a DisplayObject (null when missing), converts the second (0 when
// missing, skipped after an exception), then, unless the VM is handling an exception, calls the method through the
// thunk's member-function pointer.

namespace Scaleform
{
namespace GFx
{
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
    CheckResult Convert2Int32(long& result) const;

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
namespace fl_display
{
class __multiple_inheritance DisplayObjectContainer;
}
}
namespace Instances
{
namespace fl_display
{
class DisplayObject;
}
}

extern const TypeInfo DAT_142ed8680;   // the DisplayObject class's type info

typedef void (Instances::fl_display::DisplayObjectContainer::*DisplayObjectContainerMethod142235a00)(const Value& result,
                                                                             Instances::fl_display::DisplayObject* a0,
                                                                             long a1);
extern DisplayObjectContainerMethod142235a00 DAT_146580050;   // the thunk's method pointer (code, this adjustment)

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
            ReadArgObject(avm, DAT_142ed8680, argv[0], a0);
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
            argv[1].Convert2Int32(a1);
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
void ThunkFunc2<Instances::fl_display::DisplayObjectContainer, 17, const Value, Instances::fl_display::DisplayObject*,
                long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                                     const Value* argv)
{
    Instances::fl_display::DisplayObjectContainer* self = reinterpret_cast<Instances::fl_display::DisplayObjectContainer*>(obj.GetObject());
    UnboxArgV2<const Value, Instances::fl_display::DisplayObject*, long> args(
        vm, result, argc, argv, DefArgs2<Instances::fl_display::DisplayObject*, long>(0, 0));
    if (!vm.IsException())
        (self->*DAT_146580050)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace f4m_142235a00

// @f4 0x142235b00
namespace f4m_142235b00 {
// src: PC_PDB_2019 0x142235b00
// Scaleform AS3 thunk for BitmapData method 17 (int and int arguments, returns a uint): unboxes the arguments (defaults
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
namespace fl_display
{
class __multiple_inheritance BitmapData;
}
}

typedef void (Instances::fl_display::BitmapData::*BitmapDataMethod142235b00)(unsigned long& result, long a0, long a1);
extern BitmapDataMethod142235b00 DAT_14657fa40;   // the thunk's method pointer (code, this adjustment)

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
        kThisKind = 3,
        kKindMask = 0x1f
    };

    struct VU
    {
        unsigned long V1;
        void* V2;
    };

    Object* GetObject() const { return static_cast<Object*>(value.V2Obj); }
    CheckResult Convert2Int32(long& result) const;

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(unsigned long v)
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
            argv[0].Convert2Int32(a0);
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
            argv[1].Convert2Int32(a1);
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
void ThunkFunc2<Instances::fl_display::BitmapData, 17, unsigned long, long, long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                    Value& result, unsigned int argc,
                                                                    const Value* argv)
{
    Instances::fl_display::BitmapData* self = reinterpret_cast<Instances::fl_display::BitmapData*>(obj.GetObject());
    UnboxArgV2<unsigned long, long, long> args(
        vm, result, argc, argv,
        DefArgs2<long, long>(0, 0));
    if (!vm.IsException())
        (self->*DAT_14657fa40)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace f4m_142235b00

// @f4 0x142235c00
namespace f4m_142235c00 {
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

namespace Instances { namespace fl_display { 
class MovieClip : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::MovieClip::*DAT_1465804f0)(ASString& result);

// src: PC_PDB_2019 0x142235c00
template <>
void ThunkFunc0<Instances::fl_display::MovieClip, 1, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_display::MovieClip* obj = static_cast<Instances::fl_display::MovieClip*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*DAT_1465804f0)(args.r);
}
}   // namespace f4m_142235c00

// @f4 0x142235c70
namespace f4m_142235c70 {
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
class LoaderInfo : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::LoaderInfo::*DAT_146580440)(SPtr<Instances::fl::Object>& result);

// src: PC_PDB_2019 0x142235c70
template <>
void ThunkFunc0<Instances::fl_display::LoaderInfo, 14, SPtr<Instances::fl::Object> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::LoaderInfo* obj = static_cast<Instances::fl_display::LoaderInfo*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl::Object> args(vm, result);
    (obj->*DAT_146580440)(args.r);
}
}   // namespace f4m_142235c70

// @f4 0x142235d20
namespace f4m_142235d20 {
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
class DisplayObjectContainer : public AS3::Instances::fl::Object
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

extern void (Instances::fl_display::DisplayObject::*DAT_14657fcb0)(SPtr<Instances::fl_display::DisplayObjectContainer>& result);

// src: PC_PDB_2019 0x142235d20
template <>
void ThunkFunc0<Instances::fl_display::DisplayObject, 21, SPtr<Instances::fl_display::DisplayObjectContainer> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::DisplayObject* obj = static_cast<Instances::fl_display::DisplayObject*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_display::DisplayObjectContainer> args(vm, result);
    (obj->*DAT_14657fcb0)(args.r);
}
}   // namespace f4m_142235d20

// @f4 0x142235e80
namespace f4m_142235e80 {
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

namespace Instances { namespace fl_display { 
class Stage : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::Stage::*DAT_1465809c0)(ASString& result);

// src: PC_PDB_2019 0x142235e80
template <>
void ThunkFunc0<Instances::fl_display::Stage, 23, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_display::Stage* obj = static_cast<Instances::fl_display::Stage*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*DAT_1465809c0)(args.r);
}
}   // namespace f4m_142235e80

// @f4 0x142235fd0
namespace f4m_142235fd0 {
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

extern void (Instances::fl_display::SimpleButton::*DAT_146580710)(bool& result);

// src: PC_PDB_2019 0x142235fd0
template <>
void ThunkFunc0<Instances::fl_display::SimpleButton, 10, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_display::SimpleButton*>(_this.GetObject())->*DAT_146580710)(args.r);
}
}   // namespace f4m_142235fd0
