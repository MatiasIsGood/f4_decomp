// src/f4staging/f4blk_142180000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14218c180
namespace f4m_14218c180 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int Stat>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;

private:
    void ReleaseInternal() const;

public:
    void AddRef() const {
        ++RefCount;
        RefCount &= 0x8fbfffffU;
    }

    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template <typename T>
class SPtr {
public:
    T* pObject;

    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    ~SPtr() {
        if (pObject) {
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<T*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct Obj_14218c180 : public RefCountBaseGC<328> {};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), ValLo(other.ValLo), ValHi(other.ValHi) {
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
extern "C" void FUN_142081560(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj_14218c180* obj);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_14218c180 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_14218c180 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_14218c180 {
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_14218c180>&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_14218c180 DAT_14657e390;

static inline void AssignSPtr_14218c180(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_14218c180> p) {
    FUN_142081560(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef_14218c180() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}

static inline const Scaleform::GFx::AS3::Value& PassRef_14218c180(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_14218c180 {
    VM_14218c180* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_14218c180> arg;

    UnboxArgV0_14218c180(VM_14218c180& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_14218c180() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr_14218c180(r, arg);
        }
    }
};

struct UnboxArgV1_14218c180 : public UnboxArgV0_14218c180 {
    const Scaleform::GFx::AS3::Value* v1;

    UnboxArgV1_14218c180(VM_14218c180& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& def)
        : UnboxArgV0_14218c180(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x14218c180
void FUN_14218c180(
    const void*,
    VM_14218c180& vm,
    const ThunkInfo_14218c180& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    Scaleform::GFx::AS3::Value defVal(PassRef_14218c180(GetDef_14218c180()));
    UnboxArgV1_14218c180 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657e390.adj;
        DAT_14657e390.fn(self, args.arg, *args.v1);
    }
}
}   // namespace f4m_14218c180

// @f4 0x14218c360
namespace f4m_14218c360 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t unk00[8];
    uint8_t* pManager;
    uint8_t unk10[8];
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
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    CheckResult Convert2String(ASString& result) const;
    void AssignUnsafe(const ASString& v);
};

struct StringManager_14218c360 {
    uint8_t unk00[0x40];
    ASStringNode EmptyNode;
};

struct VMInner_14218c360 {
    uint8_t unk00[0x208];
    StringManager_14218c360* StringMgr;
};

class VM {
public:
    uint8_t unk00[0x10];
    VMInner_14218c360* Inner;
    uint8_t unk18[0x90];
    bool ExceptionThrown;
};

struct ThunkInfo {};

namespace Instances {
namespace fl {
class GlobalObjectCPP;
}
}

template <class C, unsigned int Idx, class R, class A1>
struct ThunkFunc1 {
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

struct MemberFnPtr_14218c360 {
    void (*fn)(void*, Scaleform::GFx::ASString&, const Scaleform::GFx::ASString&);
    int32_t adj;
};
extern "C" MemberFnPtr_14218c360 DAT_14657e3a0;

struct ASStringEmpty_14218c360 {
    Scaleform::GFx::ASStringNode* pNode;
    explicit ASStringEmpty_14218c360(Scaleform::GFx::ASStringNode* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            pNode->ReleaseNode();
        }
    }
    ~ASStringEmpty_14218c360() { pNode->Release(); }
};

struct BoxArgRetStr_14218c360 {
    Scaleform::GFx::AS3::VM* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::ASString r;

    BoxArgRetStr_14218c360(Scaleform::GFx::AS3::VM& v, Scaleform::GFx::AS3::Value& res)
        : vm(&v), result(&res), r(&vm->Inner->StringMgr->EmptyNode) {}
    ~BoxArgRetStr_14218c360() {
        if (!vm->ExceptionThrown) {
            result->AssignUnsafe(r);
        }
    }
};

struct UnboxArgStr_14218c360 : BoxArgRetStr_14218c360 {
    Scaleform::GFx::ASString a1;

    UnboxArgStr_14218c360(
        Scaleform::GFx::AS3::VM& v,
        Scaleform::GFx::AS3::Value& res,
        const Scaleform::GFx::ASString& def,
        unsigned int argc,
        const Scaleform::GFx::AS3::Value* argv)
        : BoxArgRetStr_14218c360(v, res), a1(def) {
        if (argc > 0) {
            uint32_t k = argv[0].Flags & 0x1fU;
            if (((k - 12U) <= 3U || k == 10U) && argv[0].ValLo == 0) {
                Scaleform::GFx::ASStringNode* nullNode = reinterpret_cast<Scaleform::GFx::ASStringNode*>(a1.pNode->pManager + 0x68);
                a1.AssignNode(nullNode);
            } else {
                argv[0].Convert2String(a1);
            }
        }
    }
};

namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: PC_PDB_2019 0x14218c360
template <>
void ThunkFunc1<Instances::fl::GlobalObjectCPP, 86, ASString, const ASString&>::Func(
    const ThunkInfo&,
    VM& vm,
    const Value& obj,
    Value& result,
    unsigned int argc,
    const Value* argv) {
    void* pObj = reinterpret_cast<void*>(obj.ValLo);
    ASStringEmpty_14218c360 def(&vm.Inner->StringMgr->EmptyNode);
    UnboxArgStr_14218c360 args(vm, result, *reinterpret_cast<const ASString*>(&def), argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(pObj) + DAT_14657e3a0.adj;
        DAT_14657e3a0.fn(self, args.r, args.a1);
    }
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_14218c360

// @f4 0x14218c4b0
namespace f4m_14218c4b0 {
// src: PC_PDB_2019 0x14218c4b0 (twin 0x14218c4b0)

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

struct StringManager_14218c4b0 {
    uint64_t f0[8];
    Scaleform::GFx::ASStringNode EmptyNode;
};
struct VMInner_14218c4b0 {
    uint64_t f0[65];
    StringManager_14218c4b0* StringMgr;
};
struct VM_14218c4b0 {
    uint64_t f0[2];
    VMInner_14218c4b0* Inner;
    uint64_t f18[18];
    bool ExceptionThrown;
};
struct ThunkInfo_14218c4b0 {
    uint64_t f0[2];
    void* obj;
};
struct MemberFnPtr_14218c4b0 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, const Scaleform::GFx::ASString&);
    int32_t adj;
};
extern "C" MemberFnPtr_14218c4b0 DAT_14657e3b0;

struct UnboxArg_14218c4b0 {
    VM_14218c4b0* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::ASString arg;

    UnboxArg_14218c4b0(VM_14218c4b0& v, Scaleform::GFx::AS3::Value& r, const Scaleform::GFx::ASString& def, uint32_t argc, const Scaleform::GFx::AS3::Value* argv)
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

struct ASStringEmpty_14218c4b0 {
    Scaleform::GFx::ASStringNode* pNode;
    explicit ASStringEmpty_14218c4b0(Scaleform::GFx::ASStringNode* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            pNode->ReleaseNode();
        }
    }
    ~ASStringEmpty_14218c4b0() { pNode->Release(); }
};

void FUN_14218c4b0(
    const void*,
    VM_14218c4b0& vm,
    const ThunkInfo_14218c4b0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    ASStringEmpty_14218c4b0 def(&vm.Inner->StringMgr->EmptyNode);
    UnboxArg_14218c4b0 args(vm, result, *reinterpret_cast<const Scaleform::GFx::ASString*>(&def), argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657e3b0.adj;
        DAT_14657e3b0.fn(self, *args.result, args.arg);
    }
}
}   // namespace f4m_14218c4b0

// @f4 0x14218c5b0
namespace f4m_14218c5b0 {
struct ASStringNode_14218c5b0;
extern void FUN_1421aca00(ASStringNode_14218c5b0* node);
struct CheckResult_14218c5b0 { bool result; };
struct Value_14218c5b0;
struct VM_14218c5b0;
struct ASString_14218c5b0;
extern const Value_14218c5b0& FUN_1420ae1d0();
extern void FUN_14207db50(const Value_14218c5b0* v);
extern void FUN_14207dae0(const Value_14218c5b0* v);
extern void FUN_1420c6b30(Value_14218c5b0* val);
extern void FUN_1420c6890(Value_14218c5b0* val);
extern void FUN_142081480(Value_14218c5b0* val, const ASString_14218c5b0& s);

struct ASStringManager_14218c5b0;
struct ASStringNode_14218c5b0 {
    uint64_t unk00;
    ASStringManager_14218c5b0* pManager;
    uint64_t unk10;
    uint32_t refCount;
};

struct ASStringManager_14218c5b0 {
    uint8_t unk00[0x40];
    ASStringNode_14218c5b0 emptyNode;
    uint8_t unk60[0x08];
    ASStringNode_14218c5b0 nullNode;
};

struct ASString_14218c5b0 {
    ASStringNode_14218c5b0* pNode;

    __forceinline ASString_14218c5b0(ASStringNode_14218c5b0* n) : pNode(n) {
        if (++pNode->refCount == 0) {
            FUN_1421aca00(pNode);
        }
    }
    __forceinline ASString_14218c5b0(ASStringNode_14218c5b0* n, int) : pNode(n) {
        ++pNode->refCount;
    }
    __forceinline ASString_14218c5b0(const ASString_14218c5b0& o) : pNode(o.pNode) {
        ++pNode->refCount;
    }
    __forceinline ~ASString_14218c5b0() {
        ASStringNode_14218c5b0* n = pNode;
        if (--n->refCount == 0) {
            FUN_1421aca00(n);
        }
    }
    __forceinline void SetNull() {
        ASStringNode_14218c5b0* nn = &pNode->pManager->nullNode;
        ++nn->refCount;
        ASStringNode_14218c5b0* old = pNode;
        if (--old->refCount == 0) {
            FUN_1421aca00(old);
        }
        pNode = nn;
    }
};

struct VU_14218c5b0 {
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
    __forceinline VU_14218c5b0() {}
};

struct Value_14218c5b0 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_14218c5b0 value;
    __forceinline bool IsWeakRef() const { return (flags & 0x200u) == 0x200u; }
    __forceinline Value_14218c5b0(const Value_14218c5b0& o)
        : flags(o.flags), bonus(o.bonus), value(o.value) {
        if ((int)(o.flags & 0x1Fu) > 9) {
            if (o.IsWeakRef()) {
                FUN_14207db50(&o);
            } else {
                FUN_14207dae0(&o);
            }
        }
    }
    __forceinline ~Value_14218c5b0() {
        if ((int)(flags & 0x1Fu) > 9) {
            if (IsWeakRef()) {
                FUN_1420c6b30(this);
            } else {
                FUN_1420c6890(this);
            }
        }
    }
};

struct StringMgrHolder_14218c5b0 {
    uint8_t unk00[0x208];
    ASStringManager_14218c5b0* stringMgr;
};
struct VM_14218c5b0 {
    uint8_t unk00[0x10];
    StringMgrHolder_14218c5b0* strHolder;
    uint8_t unk18[0x90];
    bool handleException;
};
struct DefArgs_14218c5b0 {
    Value_14218c5b0 d1;
    __forceinline DefArgs_14218c5b0(const Value_14218c5b0& p1) : d1(p1) {}
};

struct BaseA_14218c5b0 { uint64_t a; };
struct BaseB_14218c5b0 { uint64_t b; };
struct Target_14218c5b0 : BaseA_14218c5b0, BaseB_14218c5b0 {};

typedef void (Target_14218c5b0::*MethodPtr_14218c5b0)(ASString_14218c5b0&, const Value_14218c5b0&);
extern MethodPtr_14218c5b0 DAT_14657e3c0;

struct UnboxBase_14218c5b0 {
    VM_14218c5b0* vm; Value_14218c5b0* result; ASString_14218c5b0 r;
    __forceinline UnboxBase_14218c5b0(VM_14218c5b0& v, Value_14218c5b0& res) : vm(&v), result(&res), r(&vm->strHolder->stringMgr->emptyNode, 0) {}
    __forceinline ~UnboxBase_14218c5b0() { if (!vm->handleException) { FUN_142081480(result, r); } }
};
struct UnboxArgV1_14218c5b0 : UnboxBase_14218c5b0 {
    const Value_14218c5b0* a1;

    __forceinline UnboxArgV1_14218c5b0(VM_14218c5b0& v, Value_14218c5b0& res, uint32_t argc, const Value_14218c5b0* argv, const DefArgs_14218c5b0& defs)
        : UnboxBase_14218c5b0(v, res), a1(argc > 0 ? &argv[0] : &defs.d1) {
    }
};

struct ThunkInfo_14218c5b0 {};

struct ThunkFunc1_14218c5b0 {
    static void Func(const ThunkInfo_14218c5b0& ti, VM_14218c5b0& vm, const Value_14218c5b0& _this, Value_14218c5b0& result, uint32_t argc, const Value_14218c5b0* argv);
};

// src: PC_PDB_2019 0x14218c5b0
void ThunkFunc1_14218c5b0::Func(const ThunkInfo_14218c5b0& ti, VM_14218c5b0& vm, const Value_14218c5b0& _this, Value_14218c5b0& result, uint32_t argc, const Value_14218c5b0* argv) {
    Target_14218c5b0* obj = (Target_14218c5b0*)_this.value.vptr.p1;
    DefArgs_14218c5b0 defs = DefArgs_14218c5b0(Value_14218c5b0(FUN_1420ae1d0()));
    UnboxArgV1_14218c5b0 args(vm, result, argc, argv, defs);
    if (!vm.handleException) {
        (obj->*DAT_14657e3c0)(args.r, *args.a1);
    }
}
}   // namespace f4m_14218c5b0

// @f4 0x14218c740
namespace f4m_14218c740 {
struct AS3Value_14218c740;

extern "C" {
void FUN_14207db50(const AS3Value_14218c740* v);
void FUN_14207dae0(const AS3Value_14218c740* v);
void FUN_1420c6b30(AS3Value_14218c740* v);
void FUN_1420c6890(AS3Value_14218c740* v);
const AS3Value_14218c740& FUN_1420ae1d0();
}

struct VU_14218c740 {
    uint64_t lo;
    uint64_t hi;
};

struct AS3Value_14218c740 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_14218c740 value;

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    AS3Value_14218c740(const AS3Value_14218c740& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        if (other.GetKind() > kVTableIndClosure) {
            if (other.IsWeakRef()) {
                FUN_14207db50(&other);
            } else {
                FUN_14207dae0(&other);
            }
        }
    }
    ~AS3Value_14218c740();
};

AS3Value_14218c740::~AS3Value_14218c740() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            FUN_1420c6b30(this);
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_14218c740 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_14218c740 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_14218c740 {
    void (*fn)(void*, AS3Value_14218c740&, const AS3Value_14218c740&);
    int32_t adj;
};

extern "C" MemberFnPtr_14218c740 DAT_14657e3d0;

static inline AS3Value_14218c740 GetDef_14218c740() {
    return FUN_1420ae1d0();
}

static inline const AS3Value_14218c740& PassRef_14218c740(const AS3Value_14218c740& v) {
    return v;
}

struct UnboxArgV0_14218c740 {
    VM_14218c740* vm;
    AS3Value_14218c740* result;

    UnboxArgV0_14218c740(VM_14218c740& v, AS3Value_14218c740& r) : vm(&v), result(&r) {}
};

struct UnboxArgV1_14218c740 : public UnboxArgV0_14218c740 {
    const AS3Value_14218c740* v1;

    UnboxArgV1_14218c740(VM_14218c740& vm, AS3Value_14218c740& r, uint32_t argc, const AS3Value_14218c740* argv, const AS3Value_14218c740& def)
        : UnboxArgV0_14218c740(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x14218c740
void FUN_14218c740(
    const void*,
    VM_14218c740& vm,
    const ThunkInfo_14218c740& ti,
    AS3Value_14218c740& result,
    uint32_t argc,
    const AS3Value_14218c740* argv
) {
    void* obj = ti.obj;
    AS3Value_14218c740 defVal(PassRef_14218c740(GetDef_14218c740()));
    UnboxArgV1_14218c740 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657e3d0.adj;
        DAT_14657e3d0.fn(self, *args.result, *args.v1);
    }
}
}   // namespace f4m_14218c740

// @f4 0x14218c880
namespace f4m_14218c880 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t unk00[8];
    uint8_t* pManager;
    uint8_t unk10[8];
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
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    CheckResult Convert2String(ASString& result) const;
    void AssignUnsafe(const ASString& v);
};

struct StringManager_14218c880 {
    uint8_t unk00[0x40];
    ASStringNode EmptyNode;
};

struct VMInner_14218c880 {
    uint8_t unk00[0x208];
    StringManager_14218c880* StringMgr;
};

class VM {
public:
    uint8_t unk00[0x10];
    VMInner_14218c880* Inner;
    uint8_t unk18[0x90];
    bool ExceptionThrown;
};

struct ThunkInfo {};

namespace Instances {
namespace fl {
class GlobalObjectCPP;
}
}

template <class C, unsigned int Idx, class R, class A1>
struct ThunkFunc1 {
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

struct MemberFnPtr_14218c880 {
    void (*fn)(void*, Scaleform::GFx::ASString&, const Scaleform::GFx::ASString&);
    int32_t adj;
};
extern "C" MemberFnPtr_14218c880 DAT_14657e410;

struct ASStringEmpty_14218c880 {
    Scaleform::GFx::ASStringNode* pNode;
    explicit ASStringEmpty_14218c880(Scaleform::GFx::ASStringNode* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            pNode->ReleaseNode();
        }
    }
    ~ASStringEmpty_14218c880() { pNode->Release(); }
};

struct BoxArgRetStr_14218c880 {
    Scaleform::GFx::AS3::VM* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::ASString r;

    BoxArgRetStr_14218c880(Scaleform::GFx::AS3::VM& v, Scaleform::GFx::AS3::Value& res)
        : vm(&v), result(&res), r(&vm->Inner->StringMgr->EmptyNode) {}
    ~BoxArgRetStr_14218c880() {
        if (!vm->ExceptionThrown) {
            result->AssignUnsafe(r);
        }
    }
};

struct UnboxArgStr_14218c880 : BoxArgRetStr_14218c880 {
    Scaleform::GFx::ASString a1;

    UnboxArgStr_14218c880(
        Scaleform::GFx::AS3::VM& v,
        Scaleform::GFx::AS3::Value& res,
        const Scaleform::GFx::ASString& def,
        unsigned int argc,
        const Scaleform::GFx::AS3::Value* argv)
        : BoxArgRetStr_14218c880(v, res), a1(def) {
        if (argc > 0) {
            uint32_t k = argv[0].Flags & 0x1fU;
            if (((k - 12U) <= 3U || k == 10U) && argv[0].ValLo == 0) {
                Scaleform::GFx::ASStringNode* nullNode = reinterpret_cast<Scaleform::GFx::ASStringNode*>(a1.pNode->pManager + 0x68);
                a1.AssignNode(nullNode);
            } else {
                argv[0].Convert2String(a1);
            }
        }
    }
};

namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: PC_PDB_2019 0x14218c880
template <>
void ThunkFunc1<Instances::fl::GlobalObjectCPP, 93, ASString, const ASString&>::Func(
    const ThunkInfo&,
    VM& vm,
    const Value& obj,
    Value& result,
    unsigned int argc,
    const Value* argv) {
    void* pObj = reinterpret_cast<void*>(obj.ValLo);
    ASStringEmpty_14218c880 def(&vm.Inner->StringMgr->EmptyNode);
    UnboxArgStr_14218c880 args(vm, result, *reinterpret_cast<const ASString*>(&def), argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(pObj) + DAT_14657e410.adj;
        DAT_14657e410.fn(self, args.r, args.a1);
    }
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_14218c880

// @f4 0x14218c9d0
namespace f4m_14218c9d0 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t unk00[8];
    uint8_t* pManager;
    uint8_t unk10[8];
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

struct VU_14218c9d0 {
    union {
        bool VBool;
        uint64_t ValLo;
    };
    uint64_t ValHi;
    VU_14218c9d0() {}
    explicit VU_14218c9d0(bool b) : VBool(b) {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_14218c9d0 value;

    CheckResult Convert2String(ASString& result) const;
    void SetBoolUnsafe(bool b) {
        Flags = (Flags & ~0x1eU) | 1U;
        value = VU_14218c9d0(b);
    }
};

struct StringManager_14218c9d0 {
    uint8_t unk00[0x40];
    ASStringNode EmptyNode;
};

struct VMInner_14218c9d0 {
    uint8_t unk00[0x208];
    StringManager_14218c9d0* StringMgr;
};

class VM {
public:
    uint8_t unk00[0x10];
    VMInner_14218c9d0* Inner;
    uint8_t unk18[0x90];
    bool ExceptionThrown;
};

struct ThunkInfo {};

namespace Instances {
namespace fl {
class RegExp;
}
}

template <class C, unsigned int Idx, class R, class A1>
struct ThunkFunc1 {
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

struct MemberFnPtr_14218c9d0 {
    void (*fn)(void*, bool&, const Scaleform::GFx::ASString&);
    int32_t adj;
};
extern "C" MemberFnPtr_14218c9d0 DAT_14657dc50;

struct ASStringEmpty_14218c9d0 {
    Scaleform::GFx::ASStringNode* pNode;
    explicit ASStringEmpty_14218c9d0(Scaleform::GFx::ASStringNode* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            pNode->ReleaseNode();
        }
    }
    ~ASStringEmpty_14218c9d0() { pNode->Release(); }
};

struct BoxArgRetStr_14218c9d0 {
    Scaleform::GFx::AS3::VM* vm;
    Scaleform::GFx::AS3::Value* result;
    bool r;

    BoxArgRetStr_14218c9d0(Scaleform::GFx::AS3::VM& v, Scaleform::GFx::AS3::Value& res)
        : vm(&v), result(&res), r(false) {}
    ~BoxArgRetStr_14218c9d0() {
        if (!vm->ExceptionThrown) {
            result->SetBoolUnsafe(r);
        }
    }
};

struct UnboxArgStr_14218c9d0 : BoxArgRetStr_14218c9d0 {
    Scaleform::GFx::ASString a1;

    UnboxArgStr_14218c9d0(
        Scaleform::GFx::AS3::VM& v,
        Scaleform::GFx::AS3::Value& res,
        const Scaleform::GFx::ASString& def,
        unsigned int argc,
        const Scaleform::GFx::AS3::Value* argv)
        : BoxArgRetStr_14218c9d0(v, res), a1(def) {
        if (argc > 0) {
            uint32_t k = argv[0].Flags & 0x1fU;
            if (((k - 12U) <= 3U || k == 10U) && argv[0].value.ValLo == 0) {
                Scaleform::GFx::ASStringNode* nullNode = reinterpret_cast<Scaleform::GFx::ASStringNode*>(a1.pNode->pManager + 0x68);
                a1.AssignNode(nullNode);
            } else {
                argv[0].Convert2String(a1);
            }
        }
    }
};

namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: PC_PDB_2019 0x14218c9d0
template <>
void ThunkFunc1<Instances::fl::RegExp, 9, bool, const ASString&>::Func(
    const ThunkInfo&,
    VM& vm,
    const Value& obj,
    Value& result,
    unsigned int argc,
    const Value* argv) {
    void* pObj = reinterpret_cast<void*>(obj.value.ValLo);
    ASStringEmpty_14218c9d0 def(&vm.Inner->StringMgr->EmptyNode);
    UnboxArgStr_14218c9d0 args(vm, result, *reinterpret_cast<const ASString*>(&def), argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(pObj) + DAT_14657dc50.adj;
        DAT_14657dc50.fn(self, args.r, args.a1);
    }
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_14218c9d0

// @f4 0x14218cb20
namespace f4m_14218cb20 {
struct AS3Value_14218cb20;

extern "C" {
void FUN_14207db50(const AS3Value_14218cb20* v);
void FUN_14207dae0(const AS3Value_14218cb20* v);
void FUN_1420c6b30(AS3Value_14218cb20* v);
void FUN_1420c6890(AS3Value_14218cb20* v);
const AS3Value_14218cb20& FUN_1420a95a0();
}

struct VU_14218cb20 {
    uint64_t lo;
    uint64_t hi;
};

struct AS3Value_14218cb20 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_14218cb20 value;

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    AS3Value_14218cb20(const AS3Value_14218cb20& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        if (other.GetKind() > kVTableIndClosure) {
            if (other.IsWeakRef()) {
                FUN_14207db50(&other);
            } else {
                FUN_14207dae0(&other);
            }
        }
    }
    ~AS3Value_14218cb20();
};

AS3Value_14218cb20::~AS3Value_14218cb20() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            FUN_1420c6b30(this);
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_14218cb20 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_14218cb20 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_14218cb20 {
    void (*fn)(void*, AS3Value_14218cb20&, const AS3Value_14218cb20&);
    int32_t adj;
};

extern "C" MemberFnPtr_14218cb20 DAT_14657df10;

static inline AS3Value_14218cb20 GetDef_14218cb20() {
    return FUN_1420a95a0();
}

static inline const AS3Value_14218cb20& PassRef_14218cb20(const AS3Value_14218cb20& v) {
    return v;
}

struct UnboxArgV0_14218cb20 {
    VM_14218cb20* vm;
    AS3Value_14218cb20* result;

    UnboxArgV0_14218cb20(VM_14218cb20& v, AS3Value_14218cb20& r) : vm(&v), result(&r) {}
};

struct UnboxArgV1_14218cb20 : public UnboxArgV0_14218cb20 {
    const AS3Value_14218cb20* v1;

    UnboxArgV1_14218cb20(VM_14218cb20& vm, AS3Value_14218cb20& r, uint32_t argc, const AS3Value_14218cb20* argv, const AS3Value_14218cb20& def)
        : UnboxArgV0_14218cb20(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x14218cb20
void FUN_14218cb20(
    const void*,
    VM_14218cb20& vm,
    const ThunkInfo_14218cb20& ti,
    AS3Value_14218cb20& result,
    uint32_t argc,
    const AS3Value_14218cb20* argv
) {
    void* obj = ti.obj;
    AS3Value_14218cb20 defVal(PassRef_14218cb20(GetDef_14218cb20()));
    UnboxArgV1_14218cb20 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657df10.adj;
        DAT_14657df10.fn(self, *args.result, *args.v1);
    }
}
}   // namespace f4m_14218cb20

// @f4 0x14218cc60
namespace f4m_14218cc60 {
struct AS3Value_14218cc60;

extern "C" {
void FUN_14207db50(const AS3Value_14218cc60* v);
void FUN_14207dae0(const AS3Value_14218cc60* v);
void FUN_1420c6b30(AS3Value_14218cc60* v);
void FUN_1420c6890(AS3Value_14218cc60* v);
const AS3Value_14218cc60& FUN_1420a95a0();
}

struct VU_14218cc60 {
    uint64_t lo;
    uint64_t hi;
};

struct AS3Value_14218cc60 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_14218cc60 value;

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    AS3Value_14218cc60(const AS3Value_14218cc60& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        if (other.GetKind() > kVTableIndClosure) {
            if (other.IsWeakRef()) {
                FUN_14207db50(&other);
            } else {
                FUN_14207dae0(&other);
            }
        }
    }
    ~AS3Value_14218cc60();
};

AS3Value_14218cc60::~AS3Value_14218cc60() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            FUN_1420c6b30(this);
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_14218cc60 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_14218cc60 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_14218cc60 {
    void (*fn)(void*, AS3Value_14218cc60&, const AS3Value_14218cc60&);
    int32_t adj;
};

extern "C" MemberFnPtr_14218cc60 DAT_14657df20;

static inline AS3Value_14218cc60 GetDef_14218cc60() {
    return FUN_1420a95a0();
}

static inline const AS3Value_14218cc60& PassRef_14218cc60(const AS3Value_14218cc60& v) {
    return v;
}

struct UnboxArgV0_14218cc60 {
    VM_14218cc60* vm;
    AS3Value_14218cc60* result;

    UnboxArgV0_14218cc60(VM_14218cc60& v, AS3Value_14218cc60& r) : vm(&v), result(&r) {}
};

struct UnboxArgV1_14218cc60 : public UnboxArgV0_14218cc60 {
    const AS3Value_14218cc60* v1;

    UnboxArgV1_14218cc60(VM_14218cc60& vm, AS3Value_14218cc60& r, uint32_t argc, const AS3Value_14218cc60* argv, const AS3Value_14218cc60& def)
        : UnboxArgV0_14218cc60(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x14218cc60
void FUN_14218cc60(
    const void*,
    VM_14218cc60& vm,
    const ThunkInfo_14218cc60& ti,
    AS3Value_14218cc60& result,
    uint32_t argc,
    const AS3Value_14218cc60* argv
) {
    void* obj = ti.obj;
    AS3Value_14218cc60 defVal(PassRef_14218cc60(GetDef_14218cc60()));
    UnboxArgV1_14218cc60 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657df20.adj;
        DAT_14657df20.fn(self, *args.result, *args.v1);
    }
}
}   // namespace f4m_14218cc60

// @f4 0x14218cda0
namespace f4m_14218cda0 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t unk00[8];
    uint8_t* pManager;
    uint8_t unk10[8];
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

struct VU_14218cda0 {
    union {
        bool VBool;
        uint64_t ValLo;
    };
    uint64_t ValHi;
    VU_14218cda0() {}
    explicit VU_14218cda0(bool b) : VBool(b) {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_14218cda0 value;

    CheckResult Convert2String(ASString& result) const;
    void SetBoolUnsafe(bool b) {
        Flags = (Flags & ~0x1eU) | 1U;
        value = VU_14218cda0(b);
    }
};

struct StringManager_14218cda0 {
    uint8_t unk00[0x40];
    ASStringNode EmptyNode;
};

struct VMInner_14218cda0 {
    uint8_t unk00[0x208];
    StringManager_14218cda0* StringMgr;
};

class VM {
public:
    uint8_t unk00[0x10];
    VMInner_14218cda0* Inner;
    uint8_t unk18[0x90];
    bool ExceptionThrown;
};

struct ThunkInfo {};

namespace Instances {
namespace fl {
class XML;
}
}

template <class C, unsigned int Idx, class R, class A1>
struct ThunkFunc1 {
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

struct MemberFnPtr_14218cda0 {
    void (*fn)(void*, bool&, const Scaleform::GFx::ASString&);
    int32_t adj;
};
extern "C" MemberFnPtr_14218cda0 DAT_14657dc90;

struct ASStringEmpty_14218cda0 {
    Scaleform::GFx::ASStringNode* pNode;
    explicit ASStringEmpty_14218cda0(Scaleform::GFx::ASStringNode* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            pNode->ReleaseNode();
        }
    }
    ~ASStringEmpty_14218cda0() { pNode->Release(); }
};

struct BoxArgRetStr_14218cda0 {
    Scaleform::GFx::AS3::VM* vm;
    Scaleform::GFx::AS3::Value* result;
    bool r;

    BoxArgRetStr_14218cda0(Scaleform::GFx::AS3::VM& v, Scaleform::GFx::AS3::Value& res)
        : vm(&v), result(&res), r(false) {}
    ~BoxArgRetStr_14218cda0() {
        if (!vm->ExceptionThrown) {
            result->SetBoolUnsafe(r);
        }
    }
};

struct UnboxArgStr_14218cda0 : BoxArgRetStr_14218cda0 {
    Scaleform::GFx::ASString a1;

    UnboxArgStr_14218cda0(
        Scaleform::GFx::AS3::VM& v,
        Scaleform::GFx::AS3::Value& res,
        const Scaleform::GFx::ASString& def,
        unsigned int argc,
        const Scaleform::GFx::AS3::Value* argv)
        : BoxArgRetStr_14218cda0(v, res), a1(def) {
        if (argc > 0) {
            uint32_t k = argv[0].Flags & 0x1fU;
            if (((k - 12U) <= 3U || k == 10U) && argv[0].value.ValLo == 0) {
                Scaleform::GFx::ASStringNode* nullNode = reinterpret_cast<Scaleform::GFx::ASStringNode*>(a1.pNode->pManager + 0x68);
                a1.AssignNode(nullNode);
            } else {
                argv[0].Convert2String(a1);
            }
        }
    }
};

namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: PC_PDB_2019 0x14218cda0
template <>
void ThunkFunc1<Instances::fl::XML, 3, bool, const ASString&>::Func(
    const ThunkInfo&,
    VM& vm,
    const Value& obj,
    Value& result,
    unsigned int argc,
    const Value* argv) {
    void* pObj = reinterpret_cast<void*>(obj.value.ValLo);
    ASStringEmpty_14218cda0 def(&vm.Inner->StringMgr->EmptyNode);
    UnboxArgStr_14218cda0 args(vm, result, *reinterpret_cast<const ASString*>(&def), argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(pObj) + DAT_14657dc90.adj;
        DAT_14657dc90.fn(self, args.r, args.a1);
    }
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_14218cda0

// @f4 0x14218cef0
namespace f4m_14218cef0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int Stat>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;

private:
    void ReleaseInternal() const;

public:
    void AddRef() const {
        ++RefCount;
        RefCount &= 0x8fbfffffU;
    }

    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template <typename T>
class SPtr {
public:
    T* pObject;

    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    ~SPtr() {
        if (pObject) {
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<T*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct Obj_14218cef0 : public RefCountBaseGC<328> {};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), ValLo(other.ValLo), ValHi(other.ValHi) {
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
extern "C" void FUN_142081560(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj_14218cef0* obj);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_14218cef0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_14218cef0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_14218cef0 {
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_14218cef0>&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_14218cef0 DAT_14657dcb0;

static inline void AssignSPtr_14218cef0(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_14218cef0> p) {
    FUN_142081560(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef_14218cef0() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}

static inline const Scaleform::GFx::AS3::Value& PassRef_14218cef0(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_14218cef0 {
    VM_14218cef0* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_14218cef0> arg;

    UnboxArgV0_14218cef0(VM_14218cef0& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_14218cef0() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr_14218cef0(r, arg);
        }
    }
};

struct UnboxArgV1_14218cef0 : public UnboxArgV0_14218cef0 {
    const Scaleform::GFx::AS3::Value* v1;

    UnboxArgV1_14218cef0(VM_14218cef0& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& def)
        : UnboxArgV0_14218cef0(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x14218cef0
void FUN_14218cef0(
    const void*,
    VM_14218cef0& vm,
    const ThunkInfo_14218cef0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    Scaleform::GFx::AS3::Value defVal(PassRef_14218cef0(GetDef_14218cef0()));
    UnboxArgV1_14218cef0 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657dcb0.adj;
        DAT_14657dcb0.fn(self, args.arg, *args.v1);
    }
}
}   // namespace f4m_14218cef0
