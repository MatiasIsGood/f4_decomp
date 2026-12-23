// src/f4staging/f4blk_1422c0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422c4120
namespace f4m_1422c4120 {
struct ASStringNode_1422c4120;
extern void FUN_1421aca00(ASStringNode_1422c4120* node);
struct CheckResult_1422c4120 { bool result; };
struct Value_1422c4120;
struct ASString_1422c4120;
extern CheckResult_1422c4120* FUN_142087060(const Value_1422c4120* val, CheckResult_1422c4120* cr, int32_t& out);
extern CheckResult_1422c4120* FUN_142087920(const Value_1422c4120* val, CheckResult_1422c4120* cr, ASString_1422c4120& out);

struct ASStringManager_1422c4120;
struct ASStringNode_1422c4120 {
    uint64_t unk00;
    ASStringManager_1422c4120* pManager;
    uint64_t unk10;
    uint32_t refCount;
};

struct ASStringManager_1422c4120 {
    uint8_t unk00[0x40];
    ASStringNode_1422c4120 emptyNode;
    uint8_t unk60[0x08];
    ASStringNode_1422c4120 nullNode;
};

struct ASString_1422c4120 {
    ASStringNode_1422c4120* pNode;

    __forceinline ASString_1422c4120(ASStringNode_1422c4120* n) : pNode(n) {
        if (++pNode->refCount == 0) {
            FUN_1421aca00(pNode);
        }
    }
    __forceinline ASString_1422c4120(const ASString_1422c4120& o) : pNode(o.pNode) {
        ++pNode->refCount;
    }
    __forceinline ~ASString_1422c4120() {
        ASStringNode_1422c4120* n = pNode;
        if (--n->refCount == 0) {
            FUN_1421aca00(n);
        }
    }
    __forceinline void SetNull() {
        ASStringNode_1422c4120* nn = &pNode->pManager->nullNode;
        ++nn->refCount;
        ASStringNode_1422c4120* old = pNode;
        if (--old->refCount == 0) {
            FUN_1421aca00(old);
        }
        pNode = nn;
    }
};

struct VU_1422c4120 {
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
    __forceinline VU_1422c4120(int32_t v) : vint(v) {}
};

struct Value_1422c4120 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_1422c4120 value;
    __forceinline void AssignUnsafe(int32_t v) {
        flags = (flags & ~0x1Fu) | 2u;
        value = VU_1422c4120(v);
    }
};

struct StringMgrHolder_1422c4120 {
    uint8_t unk00[0x208];
    ASStringManager_1422c4120* stringMgr;
};
struct VM_1422c4120 {
    uint8_t unk00[0x10];
    struct StringMgrHolder_1422c4120* strHolder;
    uint8_t unk18[0x90];
    bool handleException;
};

struct BaseA_1422c4120 { uint64_t a; };
struct BaseB_1422c4120 { uint64_t b; };
struct Target_1422c4120 : BaseA_1422c4120, BaseB_1422c4120 {};

typedef void (Target_1422c4120::*MethodPtr_1422c4120)(int32_t&, const ASString_1422c4120&, int32_t);
extern MethodPtr_1422c4120 DAT_146581990;

struct UnboxBase_1422c4120 {
    VM_1422c4120* vm;
    Value_1422c4120* result;
    int32_t r;

    __forceinline UnboxBase_1422c4120(VM_1422c4120& v, Value_1422c4120& res)
        : vm(&v), result(&res), r(0) {}
    __forceinline ~UnboxBase_1422c4120() {
        if (!vm->handleException) {
            result->AssignUnsafe(r);
        }
    }
};
struct UnboxArgV1_1422c4120 : UnboxBase_1422c4120 {
    ASString_1422c4120 a1;

    __forceinline UnboxArgV1_1422c4120(VM_1422c4120& v, Value_1422c4120& res, uint32_t argc, const Value_1422c4120* argv, const ASString_1422c4120& d1)
        : UnboxBase_1422c4120(v, res), a1(d1) {
        if (argc > 0) {
            uint32_t kind = argv[0].flags & 0x1Fu;
            if ((((kind - 0xCu) <= 3u) || kind == 0xAu) && argv[0].value.vptr.p1 == 0) {
                a1.SetNull();
            } else {
                CheckResult_1422c4120 cr;
                FUN_142087920(&argv[0], &cr, a1);
            }
        }
    }
};
struct UnboxArgV2_1422c4120 : UnboxArgV1_1422c4120 {
    int32_t a2;

    __forceinline UnboxArgV2_1422c4120(VM_1422c4120& v, Value_1422c4120& res, uint32_t argc, const Value_1422c4120* argv, const ASString_1422c4120& d1, int32_t d2)
        : UnboxArgV1_1422c4120(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            CheckResult_1422c4120 cr; FUN_142087060(&argv[1], &cr, a2);
        }
    }
};

struct ThunkInfo_1422c4120 {};

struct ThunkFunc2_1422c4120 {
    static void Func(const ThunkInfo_1422c4120& ti, VM_1422c4120& vm, const Value_1422c4120& _this, Value_1422c4120& result, uint32_t argc, const Value_1422c4120* argv);
};

// src: PC_PDB_2019 0x1422c4120
void ThunkFunc2_1422c4120::Func(const ThunkInfo_1422c4120& ti, VM_1422c4120& vm, const Value_1422c4120& _this, Value_1422c4120& result, uint32_t argc, const Value_1422c4120* argv) {
    Target_1422c4120* obj = (Target_1422c4120*)_this.value.vptr.p1;
    ASString_1422c4120 def1(&vm.strHolder->stringMgr->emptyNode);
    UnboxArgV2_1422c4120 args(vm, result, argc, argv, def1, 0);
    if (!vm.handleException) {
        (obj->*DAT_146581990)(args.r, args.a1, args.a2);
    }
}
}   // namespace f4m_1422c4120

// @f4 0x1422c42c0
namespace f4m_1422c42c0 {
struct ASStringNode_1422c42c0;
extern void FUN_1421aca00(ASStringNode_1422c42c0* node);
struct CheckResult_1422c42c0 { bool result; };
struct Value_1422c42c0;
struct ASString_1422c42c0;
extern CheckResult_1422c42c0* FUN_142087060(const Value_1422c42c0* val, CheckResult_1422c42c0* cr, int32_t& out);
extern CheckResult_1422c42c0* FUN_142087920(const Value_1422c42c0* val, CheckResult_1422c42c0* cr, ASString_1422c42c0& out);

struct ASStringManager_1422c42c0;
struct ASStringNode_1422c42c0 {
    uint64_t unk00;
    ASStringManager_1422c42c0* pManager;
    uint64_t unk10;
    uint32_t refCount;
};

struct ASStringManager_1422c42c0 {
    uint8_t unk00[0x40];
    ASStringNode_1422c42c0 emptyNode;
    uint8_t unk60[0x08];
    ASStringNode_1422c42c0 nullNode;
};

struct ASString_1422c42c0 {
    ASStringNode_1422c42c0* pNode;

    __forceinline ASString_1422c42c0(ASStringNode_1422c42c0* n) : pNode(n) {
        if (++pNode->refCount == 0) {
            FUN_1421aca00(pNode);
        }
    }
    __forceinline ASString_1422c42c0(const ASString_1422c42c0& o) : pNode(o.pNode) {
        ++pNode->refCount;
    }
    __forceinline ~ASString_1422c42c0() {
        ASStringNode_1422c42c0* n = pNode;
        if (--n->refCount == 0) {
            FUN_1421aca00(n);
        }
    }
    __forceinline void SetNull() {
        ASStringNode_1422c42c0* nn = &pNode->pManager->nullNode;
        ++nn->refCount;
        ASStringNode_1422c42c0* old = pNode;
        if (--old->refCount == 0) {
            FUN_1421aca00(old);
        }
        pNode = nn;
    }
};

struct VU_1422c42c0 {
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
    __forceinline VU_1422c42c0(int32_t v) : vint(v) {}
};

struct Value_1422c42c0 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_1422c42c0 value;
    __forceinline void AssignUnsafe(int32_t v) {
        flags = (flags & ~0x1Fu) | 2u;
        value = VU_1422c42c0(v);
    }
};

struct StringMgrHolder_1422c42c0 {
    uint8_t unk00[0x208];
    ASStringManager_1422c42c0* stringMgr;
};
struct VM_1422c42c0 {
    uint8_t unk00[0x10];
    struct StringMgrHolder_1422c42c0* strHolder;
    uint8_t unk18[0x90];
    bool handleException;
};

struct BaseA_1422c42c0 { uint64_t a; };
struct BaseB_1422c42c0 { uint64_t b; };
struct Target_1422c42c0 : BaseA_1422c42c0, BaseB_1422c42c0 {};

typedef void (Target_1422c42c0::*MethodPtr_1422c42c0)(int32_t&, const ASString_1422c42c0&, int32_t);
extern MethodPtr_1422c42c0 DAT_1465819a0;

struct UnboxBase_1422c42c0 {
    VM_1422c42c0* vm;
    Value_1422c42c0* result;
    int32_t r;

    __forceinline UnboxBase_1422c42c0(VM_1422c42c0& v, Value_1422c42c0& res)
        : vm(&v), result(&res), r(0) {}
    __forceinline ~UnboxBase_1422c42c0() {
        if (!vm->handleException) {
            result->AssignUnsafe(r);
        }
    }
};
struct UnboxArgV1_1422c42c0 : UnboxBase_1422c42c0 {
    ASString_1422c42c0 a1;

    __forceinline UnboxArgV1_1422c42c0(VM_1422c42c0& v, Value_1422c42c0& res, uint32_t argc, const Value_1422c42c0* argv, const ASString_1422c42c0& d1)
        : UnboxBase_1422c42c0(v, res), a1(d1) {
        if (argc > 0) {
            uint32_t kind = argv[0].flags & 0x1Fu;
            if ((((kind - 0xCu) <= 3u) || kind == 0xAu) && argv[0].value.vptr.p1 == 0) {
                a1.SetNull();
            } else {
                CheckResult_1422c42c0 cr;
                FUN_142087920(&argv[0], &cr, a1);
            }
        }
    }
};
struct UnboxArgV2_1422c42c0 : UnboxArgV1_1422c42c0 {
    int32_t a2;

    __forceinline UnboxArgV2_1422c42c0(VM_1422c42c0& v, Value_1422c42c0& res, uint32_t argc, const Value_1422c42c0* argv, const ASString_1422c42c0& d1, int32_t d2)
        : UnboxArgV1_1422c42c0(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            CheckResult_1422c42c0 cr; FUN_142087060(&argv[1], &cr, a2);
        }
    }
};

struct ThunkInfo_1422c42c0 {};

struct ThunkFunc2_1422c42c0 {
    static void Func(const ThunkInfo_1422c42c0& ti, VM_1422c42c0& vm, const Value_1422c42c0& _this, Value_1422c42c0& result, uint32_t argc, const Value_1422c42c0* argv);
};

// src: PC_PDB_2019 0x1422c42c0
void ThunkFunc2_1422c42c0::Func(const ThunkInfo_1422c42c0& ti, VM_1422c42c0& vm, const Value_1422c42c0& _this, Value_1422c42c0& result, uint32_t argc, const Value_1422c42c0* argv) {
    Target_1422c42c0* obj = (Target_1422c42c0*)_this.value.vptr.p1;
    ASString_1422c42c0 def1(&vm.strHolder->stringMgr->emptyNode);
    UnboxArgV2_1422c42c0 args(vm, result, argc, argv, def1, 0x7FFFFFFF);
    if (!vm.handleException) {
        (obj->*DAT_1465819a0)(args.r, args.a1, args.a2);
    }
}
}   // namespace f4m_1422c42c0

// @f4 0x1422c4460
namespace f4m_1422c4460 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct VU_1422c4460 {
    union {
        bool VVal;
        uint64_t raw;
    };
    uint64_t hi;
    VU_1422c4460() {}
    explicit VU_1422c4460(bool v) : VVal(v) {}
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c4460 value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    void SetRet(bool v) {
        Flags = (Flags & 0xffffffe1U) | 1U;
        value = VU_1422c4460(v);
    }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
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

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_1422c4460 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c4460 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c4460 {
    void (*fn)(void*, bool&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c4460 DAT_1465818f0;

static inline Scaleform::GFx::AS3::Value GetDef1_1422c4460() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2_1422c4460() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_1422c4460(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c4460 {
    VM_1422c4460* vm;
    Scaleform::GFx::AS3::Value* result;
    bool arg;

    UnboxArgV0_1422c4460(VM_1422c4460& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r), arg(false) {}
    ~UnboxArgV0_1422c4460() {
        if (!vm->ExceptionThrown) {
            result->SetRet(arg);
        }
    }
};

struct UnboxArgV2_1422c4460 : public UnboxArgV0_1422c4460 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2_1422c4460(VM_1422c4460& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0_1422c4460(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair_1422c4460 {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair_1422c4460(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c4460
void FUN_1422c4460(
    const void*,
    VM_1422c4460& vm,
    const ThunkInfo_1422c4460& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair_1422c4460 defs(PassRef_1422c4460(GetDef1_1422c4460()), PassRef_1422c4460(GetDef2_1422c4460()));
    UnboxArgV2_1422c4460 args(vm, result, argc, argv, defs.d1, defs.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_1465818f0.adj;
        DAT_1465818f0.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace f4m_1422c4460

// @f4 0x1422c46f0
namespace f4m_1422c46f0 {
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

struct Obj_1422c46f0 : public RefCountBaseGC<328> {};

struct VU_1422c46f0 {
    uint64_t raw;
    uint64_t hi;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c46f0 value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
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
extern "C" void FUN_142081560(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj_1422c46f0* obj);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_1422c46f0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c46f0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c46f0 {
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c46f0>&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c46f0 DAT_146581920;

static inline void AssignSPtr_1422c46f0(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c46f0> p) {
    FUN_142081560(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef1_1422c46f0() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2_1422c46f0() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_1422c46f0(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c46f0 {
    VM_1422c46f0* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c46f0> arg;

    UnboxArgV0_1422c46f0(VM_1422c46f0& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_1422c46f0() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr_1422c46f0(r, arg);
        }
    }
};

struct UnboxArgV2_1422c46f0 : public UnboxArgV0_1422c46f0 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2_1422c46f0(VM_1422c46f0& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0_1422c46f0(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair_1422c46f0 {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair_1422c46f0(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c46f0
void FUN_1422c46f0(
    const void*,
    VM_1422c46f0& vm,
    const ThunkInfo_1422c46f0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair_1422c46f0 defs(PassRef_1422c46f0(GetDef1_1422c46f0()), PassRef_1422c46f0(GetDef2_1422c46f0()));
    UnboxArgV2_1422c46f0 args(vm, result, argc, argv, defs.d1, defs.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_146581920.adj;
        DAT_146581920.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace f4m_1422c46f0

// @f4 0x1422c49a0
namespace f4m_1422c49a0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct VU_1422c49a0 {
    union {
        bool VVal;
        uint64_t raw;
    };
    uint64_t hi;
    VU_1422c49a0() {}
    explicit VU_1422c49a0(bool v) : VVal(v) {}
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c49a0 value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    void SetRet(bool v) {
        Flags = (Flags & 0xffffffe1U) | 1U;
        value = VU_1422c49a0(v);
    }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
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

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_1422c49a0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c49a0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c49a0 {
    void (*fn)(void*, bool&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c49a0 DAT_146581740;

static inline Scaleform::GFx::AS3::Value GetDef1_1422c49a0() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2_1422c49a0() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_1422c49a0(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c49a0 {
    VM_1422c49a0* vm;
    Scaleform::GFx::AS3::Value* result;
    bool arg;

    UnboxArgV0_1422c49a0(VM_1422c49a0& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r), arg(false) {}
    ~UnboxArgV0_1422c49a0() {
        if (!vm->ExceptionThrown) {
            result->SetRet(arg);
        }
    }
};

struct UnboxArgV2_1422c49a0 : public UnboxArgV0_1422c49a0 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2_1422c49a0(VM_1422c49a0& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0_1422c49a0(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair_1422c49a0 {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair_1422c49a0(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c49a0
void FUN_1422c49a0(
    const void*,
    VM_1422c49a0& vm,
    const ThunkInfo_1422c49a0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair_1422c49a0 defs(PassRef_1422c49a0(GetDef1_1422c49a0()), PassRef_1422c49a0(GetDef2_1422c49a0()));
    UnboxArgV2_1422c49a0 args(vm, result, argc, argv, defs.d1, defs.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_146581740.adj;
        DAT_146581740.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace f4m_1422c49a0

// @f4 0x1422c4bf0
namespace f4m_1422c4bf0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ThunkInfo;
class VM;
class Value;

extern "C" void FUN_1420c6890(void* val);

class Value {
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void ReleaseWeakRef();

public:
    enum KindType {
        kNotANumber = 0
    };

    unsigned long Flags;
    uint64_t Bonus;
    struct VU {
        void* pInstance;
        uint64_t v[1];
    } value;

    Value() : Flags(0), Bonus(0) {}

    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & 0x1f);
    }

    bool IsWeakRef() const
    {
        return (Flags >> 9) & 1;
    }

    Value(const Value& other)
    {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value = other.value;
        other.AddRef();
    }

    ~Value()
    {
        Release();
    }

    void Release()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }

    void AddRef() const
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }

    static const Value& GetUndefined();
    static const Value& GetNull();
};

class VM {
public:
    char pad_00[0xa8];
    bool HandleException;
};

template <typename A0, typename A1>
struct DefArgs2 {
    DefArgs2(const Value& a0, const Value& a1) : a0(a0), a1(a1) {}
    Value a0;
    Value a1;
};

namespace Instances {
namespace fl_vec {
    class Base1 { char b1[8]; };
    class Base2 { char b2[8]; };
    class Vector_double : public Base1, public Base2 {
    public:
        void Method(Value&, const Value&, const Value&);
    };
}
}

namespace Impl {
    template <typename T, int N, int ArgN, typename ArgType>
    Value GetMethodDefArg(void*);

    template <>
    inline Value GetMethodDefArg<Instances::fl_vec::Vector_double, 8, 0, const Value&>(void*)
    {
        return Value::GetUndefined();
    }

    template <>
    inline Value GetMethodDefArg<Instances::fl_vec::Vector_double, 8, 1, const Value&>(void*)
    {
        return Value::GetNull();
    }
}

typedef void (Instances::fl_vec::Vector_double::*MethodPtr)(Value&, const Value&, const Value&);
extern "C" {
    extern MethodPtr DAT_146581750;
}

template <typename T, int N, typename R, typename A1, typename A2>
struct ThunkFunc2 {
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x1422c4bf0
template <>
void ThunkFunc2<
    Instances::fl_vec::Vector_double,
    8,
    const Value,
    const Value&,
    const Value&
>::Func(
    const ThunkInfo&,
    VM& vm,
    const Value& obj,
    Value& result,
    unsigned int argc,
    const Value* argv
)
{
    Instances::fl_vec::Vector_double* pThis = (Instances::fl_vec::Vector_double*)obj.value.pInstance;

    DefArgs2<const Value&, const Value&> def_ags(
        Impl::GetMethodDefArg<Instances::fl_vec::Vector_double, 8, 0, const Value&>(0),
        Impl::GetMethodDefArg<Instances::fl_vec::Vector_double, 8, 1, const Value&>(0)
    );

    const Value* a0 = (argc != 0) ? argv : &def_ags.a0;
    const Value* a1 = (argc > 1) ? argv + 1 : &def_ags.a1;

    if (!vm.HandleException)
    {
        (pThis->*DAT_146581750)(result, *a0, *a1);
    }
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422c4bf0

// @f4 0x1422c4e00
namespace f4m_1422c4e00 {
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

struct Obj_1422c4e00 : public RefCountBaseGC<328> {};

struct VU_1422c4e00 {
    uint64_t raw;
    uint64_t hi;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c4e00 value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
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
extern "C" void FUN_142081560(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj_1422c4e00* obj);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_1422c4e00 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c4e00 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c4e00 {
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c4e00>&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c4e00 DAT_146581760;

static inline void AssignSPtr_1422c4e00(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c4e00> p) {
    FUN_142081560(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef1_1422c4e00() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2_1422c4e00() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_1422c4e00(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c4e00 {
    VM_1422c4e00* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c4e00> arg;

    UnboxArgV0_1422c4e00(VM_1422c4e00& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_1422c4e00() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr_1422c4e00(r, arg);
        }
    }
};

struct UnboxArgV2_1422c4e00 : public UnboxArgV0_1422c4e00 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2_1422c4e00(VM_1422c4e00& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0_1422c4e00(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair_1422c4e00 {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair_1422c4e00(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c4e00
void FUN_1422c4e00(
    const void*,
    VM_1422c4e00& vm,
    const ThunkInfo_1422c4e00& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair_1422c4e00 defs(PassRef_1422c4e00(GetDef1_1422c4e00()), PassRef_1422c4e00(GetDef2_1422c4e00()));
    UnboxArgV2_1422c4e00 args(vm, result, argc, argv, defs.d1, defs.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_146581760.adj;
        DAT_146581760.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace f4m_1422c4e00
