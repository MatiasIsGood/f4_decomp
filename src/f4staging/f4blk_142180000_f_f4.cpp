// src/f4staging/f4blk_142180000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14218f0f0
namespace f4m_14218f0f0 {
struct AS3Value_14218f0f0;

extern "C" {
void FUN_14207db50(const AS3Value_14218f0f0* v);
void FUN_14207dae0(const AS3Value_14218f0f0* v);
void FUN_1420c6b30(AS3Value_14218f0f0* v);
void FUN_1420c6890(AS3Value_14218f0f0* v);
const AS3Value_14218f0f0& FUN_1420ae1d0();
}

struct VU_14218f0f0 {
    uint64_t lo;
    uint64_t hi;
};

struct AS3Value_14218f0f0 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_14218f0f0 value;

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    AS3Value_14218f0f0(const AS3Value_14218f0f0& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        if (other.GetKind() > kVTableIndClosure) {
            if (other.IsWeakRef()) {
                FUN_14207db50(&other);
            } else {
                FUN_14207dae0(&other);
            }
        }
    }
    ~AS3Value_14218f0f0();
};

AS3Value_14218f0f0::~AS3Value_14218f0f0() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            FUN_1420c6b30(this);
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_14218f0f0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_14218f0f0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_14218f0f0 {
    void (*fn)(void*, AS3Value_14218f0f0&, const AS3Value_14218f0f0&);
    int32_t adj;
};

extern "C" MemberFnPtr_14218f0f0 DAT_14657e1c0;

static inline AS3Value_14218f0f0 GetDef_14218f0f0() {
    return FUN_1420ae1d0();
}

static inline const AS3Value_14218f0f0& PassRef_14218f0f0(const AS3Value_14218f0f0& v) {
    return v;
}

struct UnboxArgV0_14218f0f0 {
    VM_14218f0f0* vm;
    AS3Value_14218f0f0* result;

    UnboxArgV0_14218f0f0(VM_14218f0f0& v, AS3Value_14218f0f0& r) : vm(&v), result(&r) {}
};

struct UnboxArgV1_14218f0f0 : public UnboxArgV0_14218f0f0 {
    const AS3Value_14218f0f0* v1;

    UnboxArgV1_14218f0f0(VM_14218f0f0& vm, AS3Value_14218f0f0& r, uint32_t argc, const AS3Value_14218f0f0* argv, const AS3Value_14218f0f0& def)
        : UnboxArgV0_14218f0f0(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x14218f0f0
void FUN_14218f0f0(
    const void*,
    VM_14218f0f0& vm,
    const ThunkInfo_14218f0f0& ti,
    AS3Value_14218f0f0& result,
    uint32_t argc,
    const AS3Value_14218f0f0* argv
) {
    void* obj = ti.obj;
    AS3Value_14218f0f0 defVal(PassRef_14218f0f0(GetDef_14218f0f0()));
    UnboxArgV1_14218f0f0 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657e1c0.adj;
        DAT_14657e1c0.fn(self, *args.result, *args.v1);
    }
}
}   // namespace f4m_14218f0f0

// @f4 0x14218f230
namespace f4m_14218f230 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct VU_14218f230 {
    union {
        bool VBool;
        uint64_t raw;
    };
    uint64_t hi;
    VU_14218f230() {}
    explicit VU_14218f230(bool b) : VBool(b) {}
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_14218f230 value;

    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    void SetBool(bool b) {
        Flags = (Flags & 0xffffffe1U) | 1U;
        value = VU_14218f230(b);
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

struct ThunkInfo_14218f230 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_14218f230 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_14218f230 {
    void (*fn)(void*, bool&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_14218f230 DAT_14657e000;

static inline Scaleform::GFx::AS3::Value GetDef_14218f230() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_14218f230(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_14218f230 {
    VM_14218f230* vm;
    Scaleform::GFx::AS3::Value* result;
    bool arg;

    UnboxArgV0_14218f230(VM_14218f230& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r), arg(false) {}
    ~UnboxArgV0_14218f230() {
        if (!vm->ExceptionThrown) {
            result->SetBool(arg);
        }
    }
};

struct UnboxArgV1_14218f230 : public UnboxArgV0_14218f230 {
    const Scaleform::GFx::AS3::Value* v1;

    UnboxArgV1_14218f230(VM_14218f230& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& def)
        : UnboxArgV0_14218f230(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x14218f230
void FUN_14218f230(
    const void*,
    VM_14218f230& vm,
    const ThunkInfo_14218f230& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    Scaleform::GFx::AS3::Value defVal(PassRef_14218f230(GetDef_14218f230()));
    UnboxArgV1_14218f230 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657e000.adj;
        DAT_14657e000.fn(self, args.arg, *args.v1);
    }
}
}   // namespace f4m_14218f230

// @f4 0x14218f3f0
namespace f4m_14218f3f0 {
struct RefObj_14218f3f0;
extern void FUN_1420c6790(RefObj_14218f3f0* obj);
struct CheckResult_14218f3f0 { bool result; };
struct Value_14218f3f0;
extern CheckResult_14218f3f0* FUN_142087060(const Value_14218f3f0* val, CheckResult_14218f3f0* cr, int32_t& out);
extern void FUN_142081560(Value_14218f3f0* val, RefObj_14218f3f0* obj);

struct RefObj_14218f3f0 {
    uint8_t unk00[0x20];
    uint32_t refCount;
};

struct SPtr_14218f3f0 {
    RefObj_14218f3f0* pObject;

    __forceinline SPtr_14218f3f0(RefObj_14218f3f0* p = 0) : pObject(p) {
        if (pObject) {
            ++pObject->refCount;
            pObject->refCount &= 0x8FBFFFFFu;
        }
    }
    __forceinline SPtr_14218f3f0(const SPtr_14218f3f0& o) : pObject(o.pObject) {
        if (pObject) {
            ++pObject->refCount;
            pObject->refCount &= 0x8FBFFFFFu;
        }
    }
    __forceinline ~SPtr_14218f3f0() {
        if (pObject && !(((uintptr_t)pObject) & 1u)) {
            RefObj_14218f3f0* p = pObject;
            uint32_t rc = p->refCount;
            if (rc & 0x3FFFFFu) {
                p->refCount = rc - 1;
                FUN_1420c6790(p);
            }
        }
    }
};

struct VU_14218f3f0 {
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
    
};

struct Value_14218f3f0 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_14218f3f0 value;
    __forceinline void AssignUnsafe(const SPtr_14218f3f0& v) {
        SPtr_14218f3f0 tmp(v);
        FUN_142081560(this, tmp.pObject);
    }
};

struct VM_14218f3f0 {
    uint8_t unk00[0xA8];
    bool handleException;
};

struct BaseA_14218f3f0 { uint64_t a; };
struct BaseB_14218f3f0 { uint64_t b; };
struct Target_14218f3f0 : BaseA_14218f3f0, BaseB_14218f3f0 {};

typedef void (Target_14218f3f0::*MethodPtr_14218f3f0)(SPtr_14218f3f0&, int32_t, int32_t);
extern MethodPtr_14218f3f0 DAT_14657db00;

struct UnboxBase_14218f3f0 {
    VM_14218f3f0* vm;
    Value_14218f3f0* result;
    SPtr_14218f3f0 r;

    __forceinline UnboxBase_14218f3f0(VM_14218f3f0& v, Value_14218f3f0& res)
        : vm(&v), result(&res), r(0) {}
    __forceinline ~UnboxBase_14218f3f0() {
        if (!vm->handleException) {
            result->AssignUnsafe(r);
        }
    }
};
struct UnboxArgV1_14218f3f0 : UnboxBase_14218f3f0 {
    int32_t a1;

    __forceinline UnboxArgV1_14218f3f0(VM_14218f3f0& v, Value_14218f3f0& res, uint32_t argc, const Value_14218f3f0* argv, int32_t d1)
        : UnboxBase_14218f3f0(v, res), a1(d1) {
        if (argc > 0) {
            CheckResult_14218f3f0 cr; FUN_142087060(&argv[0], &cr, a1);
        }
    }
};
struct UnboxArgV2_14218f3f0 : UnboxArgV1_14218f3f0 {
    int32_t a2;

    __forceinline UnboxArgV2_14218f3f0(VM_14218f3f0& v, Value_14218f3f0& res, uint32_t argc, const Value_14218f3f0* argv, int32_t d1, int32_t d2)
        : UnboxArgV1_14218f3f0(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            CheckResult_14218f3f0 cr; FUN_142087060(&argv[1], &cr, a2);
        }
    }
};

struct ThunkInfo_14218f3f0 {};

struct ThunkFunc2_14218f3f0 {
    static void Func(const ThunkInfo_14218f3f0& ti, VM_14218f3f0& vm, const Value_14218f3f0& _this, Value_14218f3f0& result, uint32_t argc, const Value_14218f3f0* argv);
};

// src: PC_PDB_2019 0x14218f3f0
void ThunkFunc2_14218f3f0::Func(const ThunkInfo_14218f3f0& ti, VM_14218f3f0& vm, const Value_14218f3f0& _this, Value_14218f3f0& result, uint32_t argc, const Value_14218f3f0* argv) {
    Target_14218f3f0* obj = (Target_14218f3f0*)_this.value.vptr.p1;
    UnboxArgV2_14218f3f0 args(vm, result, argc, argv, 0, 0xFFFFFF);
    if (!vm.handleException) {
        (obj->*DAT_14657db00)(args.r, args.a1, args.a2);
    }
}
}   // namespace f4m_14218f3f0

// @f4 0x14218f580
namespace f4m_14218f580 {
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

struct Obj_14218f580 : public RefCountBaseGC<328> {};

struct VU_14218f580 {
    uint64_t raw;
    uint64_t hi;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_14218f580 value;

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
extern "C" void FUN_142081560(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj_14218f580* obj);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_14218f580 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_14218f580 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_14218f580 {
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_14218f580>&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_14218f580 DAT_14657db80;

static inline void AssignSPtr_14218f580(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_14218f580> p) {
    FUN_142081560(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef1_14218f580() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2_14218f580() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_14218f580(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_14218f580 {
    VM_14218f580* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_14218f580> arg;

    UnboxArgV0_14218f580(VM_14218f580& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_14218f580() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr_14218f580(r, arg);
        }
    }
};

struct UnboxArgV2_14218f580 : public UnboxArgV0_14218f580 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2_14218f580(VM_14218f580& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0_14218f580(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair_14218f580 {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair_14218f580(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x14218f580
void FUN_14218f580(
    const void*,
    VM_14218f580& vm,
    const ThunkInfo_14218f580& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair_14218f580 defs(PassRef_14218f580(GetDef1_14218f580()), PassRef_14218f580(GetDef2_14218f580()));
    UnboxArgV2_14218f580 args(vm, result, argc, argv, defs.d1, defs.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657db80.adj;
        DAT_14657db80.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace f4m_14218f580

// @f4 0x14218fa40
namespace f4m_14218fa40 {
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

struct Obj_14218fa40 : public RefCountBaseGC<328> {};

struct VU_14218fa40 {
    uint64_t raw;
    uint64_t hi;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_14218fa40 value;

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
extern "C" void FUN_142081560(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj_14218fa40* obj);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_14218fa40 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_14218fa40 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_14218fa40 {
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_14218fa40>&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_14218fa40 DAT_14657dba0;

static inline void AssignSPtr_14218fa40(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_14218fa40> p) {
    FUN_142081560(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef1_14218fa40() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2_14218fa40() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_14218fa40(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_14218fa40 {
    VM_14218fa40* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_14218fa40> arg;

    UnboxArgV0_14218fa40(VM_14218fa40& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_14218fa40() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr_14218fa40(r, arg);
        }
    }
};

struct UnboxArgV2_14218fa40 : public UnboxArgV0_14218fa40 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2_14218fa40(VM_14218fa40& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0_14218fa40(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair_14218fa40 {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair_14218fa40(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x14218fa40
void FUN_14218fa40(
    const void*,
    VM_14218fa40& vm,
    const ThunkInfo_14218fa40& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair_14218fa40 defs(PassRef_14218fa40(GetDef1_14218fa40()), PassRef_14218fa40(GetDef2_14218fa40()));
    UnboxArgV2_14218fa40 args(vm, result, argc, argv, defs.d1, defs.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657dba0.adj;
        DAT_14657dba0.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace f4m_14218fa40

// @f4 0x14218fcf0
namespace f4m_14218fcf0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct VU_14218fcf0 {
    union {
        bool VVal;
        uint64_t raw;
    };
    uint64_t hi;
    VU_14218fcf0() {}
    explicit VU_14218fcf0(bool v) : VVal(v) {}
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_14218fcf0 value;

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
        value = VU_14218fcf0(v);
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

struct ThunkInfo_14218fcf0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_14218fcf0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_14218fcf0 {
    void (*fn)(void*, bool&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_14218fcf0 DAT_14657dbb0;

static inline Scaleform::GFx::AS3::Value GetDef1_14218fcf0() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2_14218fcf0() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_14218fcf0(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_14218fcf0 {
    VM_14218fcf0* vm;
    Scaleform::GFx::AS3::Value* result;
    bool arg;

    UnboxArgV0_14218fcf0(VM_14218fcf0& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r), arg(false) {}
    ~UnboxArgV0_14218fcf0() {
        if (!vm->ExceptionThrown) {
            result->SetRet(arg);
        }
    }
};

struct UnboxArgV2_14218fcf0 : public UnboxArgV0_14218fcf0 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2_14218fcf0(VM_14218fcf0& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0_14218fcf0(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair_14218fcf0 {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair_14218fcf0(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x14218fcf0
void FUN_14218fcf0(
    const void*,
    VM_14218fcf0& vm,
    const ThunkInfo_14218fcf0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair_14218fcf0 defs(PassRef_14218fcf0(GetDef1_14218fcf0()), PassRef_14218fcf0(GetDef2_14218fcf0()));
    UnboxArgV2_14218fcf0 args(vm, result, argc, argv, defs.d1, defs.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657dbb0.adj;
        DAT_14657dbb0.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace f4m_14218fcf0

// @f4 0x14218ff60
namespace f4m_14218ff60 {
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

struct Obj_14218ff60 : public RefCountBaseGC<328> {};

struct VU_14218ff60 {
    uint64_t raw;
    uint64_t hi;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_14218ff60 value;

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
extern "C" void FUN_142081560(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj_14218ff60* obj);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_14218ff60 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_14218ff60 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_14218ff60 {
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_14218ff60>&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_14218ff60 DAT_14657db40;

static inline void AssignSPtr_14218ff60(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_14218ff60> p) {
    FUN_142081560(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef1_14218ff60() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2_14218ff60() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_14218ff60(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_14218ff60 {
    VM_14218ff60* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_14218ff60> arg;

    UnboxArgV0_14218ff60(VM_14218ff60& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_14218ff60() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr_14218ff60(r, arg);
        }
    }
};

struct UnboxArgV2_14218ff60 : public UnboxArgV0_14218ff60 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2_14218ff60(VM_14218ff60& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0_14218ff60(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair_14218ff60 {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair_14218ff60(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x14218ff60
void FUN_14218ff60(
    const void*,
    VM_14218ff60& vm,
    const ThunkInfo_14218ff60& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair_14218ff60 defs(PassRef_14218ff60(GetDef1_14218ff60()), PassRef_14218ff60(GetDef2_14218ff60()));
    UnboxArgV2_14218ff60 args(vm, result, argc, argv, defs.d1, defs.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657db40.adj;
        DAT_14657db40.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace f4m_14218ff60
