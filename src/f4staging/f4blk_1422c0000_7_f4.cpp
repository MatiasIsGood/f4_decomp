// src/f4staging/f4blk_1422c0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422c7070
namespace f4m_1422c7070 {
struct Value_1422c7070;
struct CheckResult_1422c7070 { bool result; };

extern const Value_1422c7070& FUN_1420ae1d0();
extern void FUN_14207db50(const Value_1422c7070* v);
extern void FUN_14207dae0(const Value_1422c7070* v);
extern void FUN_1420c6b30(Value_1422c7070* v);
extern void FUN_1420c6890(Value_1422c7070* v);
extern CheckResult_1422c7070* FUN_142087060(const Value_1422c7070* val, CheckResult_1422c7070* cr, int32_t& out);

struct VU_1422c7070 {
    union {
        int32_t vint;
        struct { void* p1; void* p2; } vptr;
    };
    __forceinline VU_1422c7070() {}
    __forceinline VU_1422c7070(int32_t v) : vint(v) {}
};

struct Value_1422c7070 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_1422c7070 value;

    __forceinline bool IsWeakRef() const { return (flags & 0x200u) == 0x200u; }
    __forceinline Value_1422c7070(const Value_1422c7070& o)
        : flags(o.flags), bonus(o.bonus), value(o.value) {
        if ((int)(o.flags & 0x1Fu) > 9) {
            if (o.IsWeakRef()) {
                FUN_14207db50(&o);
            } else {
                FUN_14207dae0(&o);
            }
        }
    }
    __forceinline ~Value_1422c7070() {
        if ((int)(flags & 0x1Fu) > 9) {
            if (IsWeakRef()) {
                FUN_1420c6b30(this);
            } else {
                FUN_1420c6890(this);
            }
        }
    }
    __forceinline void AssignUnsafe(int32_t v) {
        flags = (flags & ~0x1Fu) | 2u;
        value = VU_1422c7070(v);
    }
};

struct DefArgs_1422c7070 {
    Value_1422c7070 d1;
    int32_t d2;
    __forceinline DefArgs_1422c7070(const Value_1422c7070& a, int32_t b) : d1(a), d2(b) {}
};

struct VM_1422c7070 { uint8_t unk00[0xA8]; bool handleException; };
struct BaseA_1422c7070 { uint64_t a; };
struct BaseB_1422c7070 { uint64_t b; };
struct Target_1422c7070 : BaseA_1422c7070, BaseB_1422c7070 {};
typedef void (Target_1422c7070::*MethodPtr_1422c7070)(int32_t&, const Value_1422c7070&, int32_t);
extern MethodPtr_1422c7070 DAT_1465813e0;

struct UnboxBase_1422c7070 {
    VM_1422c7070* vm; Value_1422c7070* result; int32_t r;
    __forceinline UnboxBase_1422c7070(VM_1422c7070& v, Value_1422c7070& res) : vm(&v), result(&res), r(0) {}
    __forceinline ~UnboxBase_1422c7070() {
        if (!vm->handleException) { result->AssignUnsafe(r); }
    }
};
struct UnboxArgV1_1422c7070 : UnboxBase_1422c7070 {
    const Value_1422c7070* a1;
    __forceinline UnboxArgV1_1422c7070(VM_1422c7070& v, Value_1422c7070& res, uint32_t argc, const Value_1422c7070* argv, const Value_1422c7070& d1)
        : UnboxBase_1422c7070(v, res), a1(argc > 0 ? &argv[0] : &d1) {}
};
struct UnboxArgV2_1422c7070 : UnboxArgV1_1422c7070 {
    int32_t a2;
    __forceinline UnboxArgV2_1422c7070(VM_1422c7070& v, Value_1422c7070& res, uint32_t argc, const Value_1422c7070* argv, const DefArgs_1422c7070& defs)
        : UnboxArgV1_1422c7070(v, res, argc, argv, defs.d1), a2(defs.d2) {
        if (!v.handleException && argc > 1) {
            CheckResult_1422c7070 cr;
            FUN_142087060(&argv[1], &cr, a2);
        }
    }
};
struct ThunkInfo_1422c7070 {};
struct ThunkFunc2_1422c7070 {
    static void Func(const ThunkInfo_1422c7070& ti, VM_1422c7070& vm, const Value_1422c7070& _this, Value_1422c7070& result, uint32_t argc, const Value_1422c7070* argv);
};
// src: PC_PDB_2019 0x1422c7070
void ThunkFunc2_1422c7070::Func(const ThunkInfo_1422c7070& ti, VM_1422c7070& vm, const Value_1422c7070& _this, Value_1422c7070& result, uint32_t argc, const Value_1422c7070* argv) {
    Target_1422c7070* obj = (Target_1422c7070*)_this.value.vptr.p1;
    DefArgs_1422c7070 defs(Value_1422c7070(FUN_1420ae1d0()), 0x7FFFFFFF);
    UnboxArgV2_1422c7070 args(vm, result, argc, argv, defs);
    if (!vm.handleException) {
        (obj->*DAT_1465813e0)(args.r, *args.a1, args.a2);
    }
}
}   // namespace f4m_1422c7070

// @f4 0x1422c7240
namespace f4m_1422c7240 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct VU_1422c7240 {
    union {
        bool VVal;
        uint64_t raw;
    };
    uint64_t hi;
    VU_1422c7240() {}
    explicit VU_1422c7240(bool v) : VVal(v) {}
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c7240 value;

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
        value = VU_1422c7240(v);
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

struct ThunkInfo_1422c7240 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c7240 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c7240 {
    void (*fn)(void*, bool&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c7240 DAT_146581330;

static inline Scaleform::GFx::AS3::Value GetDef1_1422c7240() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2_1422c7240() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_1422c7240(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c7240 {
    VM_1422c7240* vm;
    Scaleform::GFx::AS3::Value* result;
    bool arg;

    UnboxArgV0_1422c7240(VM_1422c7240& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r), arg(false) {}
    ~UnboxArgV0_1422c7240() {
        if (!vm->ExceptionThrown) {
            result->SetRet(arg);
        }
    }
};

struct UnboxArgV2_1422c7240 : public UnboxArgV0_1422c7240 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2_1422c7240(VM_1422c7240& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0_1422c7240(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair_1422c7240 {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair_1422c7240(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c7240
void FUN_1422c7240(
    const void*,
    VM_1422c7240& vm,
    const ThunkInfo_1422c7240& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair_1422c7240 defs(PassRef_1422c7240(GetDef1_1422c7240()), PassRef_1422c7240(GetDef2_1422c7240()));
    UnboxArgV2_1422c7240 args(vm, result, argc, argv, defs.d1, defs.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_146581330.adj;
        DAT_146581330.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace f4m_1422c7240

// @f4 0x1422c74d0
namespace f4m_1422c74d0 {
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

struct Obj_1422c74d0 : public RefCountBaseGC<328> {};

struct VU_1422c74d0 {
    uint64_t raw;
    uint64_t hi;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c74d0 value;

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
extern "C" void FUN_142081560(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj_1422c74d0* obj);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_1422c74d0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c74d0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c74d0 {
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c74d0>&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c74d0 DAT_146581360;

static inline void AssignSPtr_1422c74d0(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c74d0> p) {
    FUN_142081560(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef1_1422c74d0() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2_1422c74d0() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_1422c74d0(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c74d0 {
    VM_1422c74d0* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c74d0> arg;

    UnboxArgV0_1422c74d0(VM_1422c74d0& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_1422c74d0() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr_1422c74d0(r, arg);
        }
    }
};

struct UnboxArgV2_1422c74d0 : public UnboxArgV0_1422c74d0 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2_1422c74d0(VM_1422c74d0& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0_1422c74d0(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair_1422c74d0 {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair_1422c74d0(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c74d0
void FUN_1422c74d0(
    const void*,
    VM_1422c74d0& vm,
    const ThunkInfo_1422c74d0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair_1422c74d0 defs(PassRef_1422c74d0(GetDef1_1422c74d0()), PassRef_1422c74d0(GetDef2_1422c74d0()));
    UnboxArgV2_1422c74d0 args(vm, result, argc, argv, defs.d1, defs.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_146581360.adj;
        DAT_146581360.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace f4m_1422c74d0

// @f4 0x1422c7780
namespace f4m_1422c7780 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct VU_1422c7780 {
    union {
        bool VVal;
        uint64_t raw;
    };
    uint64_t hi;
    VU_1422c7780() {}
    explicit VU_1422c7780(bool v) : VVal(v) {}
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c7780 value;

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
        value = VU_1422c7780(v);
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

struct ThunkInfo_1422c7780 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c7780 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c7780 {
    void (*fn)(void*, bool&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c7780 DAT_1465815d0;

static inline Scaleform::GFx::AS3::Value GetDef1_1422c7780() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2_1422c7780() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_1422c7780(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c7780 {
    VM_1422c7780* vm;
    Scaleform::GFx::AS3::Value* result;
    bool arg;

    UnboxArgV0_1422c7780(VM_1422c7780& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r), arg(false) {}
    ~UnboxArgV0_1422c7780() {
        if (!vm->ExceptionThrown) {
            result->SetRet(arg);
        }
    }
};

struct UnboxArgV2_1422c7780 : public UnboxArgV0_1422c7780 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2_1422c7780(VM_1422c7780& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0_1422c7780(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair_1422c7780 {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair_1422c7780(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c7780
void FUN_1422c7780(
    const void*,
    VM_1422c7780& vm,
    const ThunkInfo_1422c7780& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair_1422c7780 defs(PassRef_1422c7780(GetDef1_1422c7780()), PassRef_1422c7780(GetDef2_1422c7780()));
    UnboxArgV2_1422c7780 args(vm, result, argc, argv, defs.d1, defs.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_1465815d0.adj;
        DAT_1465815d0.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace f4m_1422c7780

// @f4 0x1422c7be0
namespace f4m_1422c7be0 {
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

struct Obj_1422c7be0 : public RefCountBaseGC<328> {};

struct VU_1422c7be0 {
    uint64_t raw;
    uint64_t hi;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c7be0 value;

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
extern "C" void FUN_142081560(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj_1422c7be0* obj);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_1422c7be0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c7be0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c7be0 {
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c7be0>&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c7be0 DAT_1465815f0;

static inline void AssignSPtr_1422c7be0(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c7be0> p) {
    FUN_142081560(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef1_1422c7be0() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2_1422c7be0() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_1422c7be0(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c7be0 {
    VM_1422c7be0* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c7be0> arg;

    UnboxArgV0_1422c7be0(VM_1422c7be0& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_1422c7be0() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr_1422c7be0(r, arg);
        }
    }
};

struct UnboxArgV2_1422c7be0 : public UnboxArgV0_1422c7be0 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2_1422c7be0(VM_1422c7be0& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0_1422c7be0(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair_1422c7be0 {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair_1422c7be0(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c7be0
void FUN_1422c7be0(
    const void*,
    VM_1422c7be0& vm,
    const ThunkInfo_1422c7be0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair_1422c7be0 defs(PassRef_1422c7be0(GetDef1_1422c7be0()), PassRef_1422c7be0(GetDef2_1422c7be0()));
    UnboxArgV2_1422c7be0 args(vm, result, argc, argv, defs.d1, defs.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_1465815f0.adj;
        DAT_1465815f0.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace f4m_1422c7be0

// @f4 0x1422c7ef0
namespace f4m_1422c7ef0 {
// src: PC_PDB_2019 0x1422c7ef0
// Scaleform AS3 thunk for Vector_uint method 21 (uint and int arguments, returns a int): unboxes the arguments (defaults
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
namespace fl_vec
{
class __multiple_inheritance Vector_uint;
}
}

typedef void (Instances::fl_vec::Vector_uint::*Vector_uintMethod1422c7ef0)(long& result, unsigned long a0, long a1);
extern Vector_uintMethod1422c7ef0 DAT_1465816b0;   // the thunk's method pointer (code, this adjustment)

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
        kThisKind = 2,
        kKindMask = 0x1f
    };

    struct VU
    {
        long V1;
        void* V2;
    };

    Object* GetObject() const { return static_cast<Object*>(value.V2Obj); }
    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(long v)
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
            argv[0].Convert2UInt32(a0);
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
void ThunkFunc2<Instances::fl_vec::Vector_uint, 21, long, unsigned long, long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                    Value& result, unsigned int argc,
                                                                    const Value* argv)
{
    Instances::fl_vec::Vector_uint* self = reinterpret_cast<Instances::fl_vec::Vector_uint*>(obj.GetObject());
    UnboxArgV2<long, unsigned long, long> args(
        vm, result, argc, argv,
        DefArgs2<unsigned long, long>(0, 0));
    if (!vm.IsException())
        (self->*DAT_1465816b0)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace f4m_1422c7ef0

// @f4 0x1422c7ff0
namespace f4m_1422c7ff0 {
struct CheckResult_1422c7ff0 { bool ok; };

struct VU_1422c7ff0 {
    union {
        int32_t vInt;
        uint32_t vUInt;
        uint64_t raw0;
    };
    uint64_t raw1;
    explicit VU_1422c7ff0(int32_t v) : vInt(v) {}
};

struct Value_1422c7ff0 {
    uint32_t flags;
    uint32_t pad04;
    void* bonus;
    VU_1422c7ff0 value;

    void SetSInt32(int32_t v) {
        flags = (flags & 0xffffffe2u) | 2u;
        VU_1422c7ff0 vu(v);
        value = vu;
    }
};

struct VM_1422c7ff0 { uint8_t pad00[0xa8]; bool exception; };
struct BaseA_1422c7ff0 { void* a; };
struct BaseB_1422c7ff0 { void* b; };
struct Obj_1422c7ff0 : BaseA_1422c7ff0, BaseB_1422c7ff0 {};

typedef void (Obj_1422c7ff0::*Method_1422c7ff0)(int32_t&, uint32_t, int32_t);
extern "C" Method_1422c7ff0 DAT_1465816c0;
extern "C" CheckResult_1422c7ff0* FUN_142087060(const Value_1422c7ff0* self, CheckResult_1422c7ff0* outRet, int32_t* outVal);
extern "C" CheckResult_1422c7ff0* FUN_142088350(const Value_1422c7ff0* self, CheckResult_1422c7ff0* outRet, uint32_t* outVal);

struct CallState_1422c7ff0 {
    VM_1422c7ff0& vm;
    Value_1422c7ff0& result;
    int32_t resVal;
    uint32_t pad14;
    uint32_t a1;
    uint32_t pad1c;
    int32_t a2;
    CallState_1422c7ff0(VM_1422c7ff0& v, Value_1422c7ff0& r) : vm(v), result(r), resVal(0), a1(0) {}
    ~CallState_1422c7ff0() {
        if (!vm.exception) {
            result.SetSInt32(resVal);
        }
    }
};

// Dispatches a 2-argument Scaleform AS3 method returning a 32-bit integer.
// src: PC_PDB_2019 0x1422c7ff0
void Func_1422c7ff0(
    const void* ti,
    VM_1422c7ff0& vm,
    const Value_1422c7ff0& selfVal,
    Value_1422c7ff0& result,
    uint32_t argc,
    const Value_1422c7ff0* argv)
{
    (void)ti;
    Obj_1422c7ff0* obj = reinterpret_cast<Obj_1422c7ff0*>(selfVal.value.raw0);
    CallState_1422c7ff0 st(vm, result);
    if (argc > 0) {
        CheckResult_1422c7ff0 cr;
        FUN_142088350(&argv[0], &cr, &st.a1);
    }
    st.a2 = 0x7fffffff;
    if (!vm.exception) {
        if (argc > 1) {
            CheckResult_1422c7ff0 cr;
            FUN_142087060(&argv[1], &cr, &st.a2);
        }
        if (!vm.exception) {
            (obj->*DAT_1465816c0)(st.resVal, st.a1, st.a2);
        }
    }
}
}   // namespace f4m_1422c7ff0
