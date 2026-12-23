// src/f4staging/f4blk_1422c0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422c60f0
namespace f4m_1422c60f0 {
struct CheckResult_1422c60f0 { bool ok; };

struct VU_1422c60f0 {
    union {
        int32_t vInt;
        uint32_t vUInt;
        uint64_t raw0;
    };
    uint64_t raw1;
    explicit VU_1422c60f0(int32_t v) : vInt(v) {}
};

struct Value_1422c60f0 {
    uint32_t flags;
    uint32_t pad04;
    void* bonus;
    VU_1422c60f0 value;

    void SetSInt32(int32_t v) {
        flags = (flags & 0xffffffe2u) | 2u;
        VU_1422c60f0 vu(v);
        value = vu;
    }
};

struct VM_1422c60f0 { uint8_t pad00[0xa8]; bool exception; };
struct BaseA_1422c60f0 { void* a; };
struct BaseB_1422c60f0 { void* b; };
struct Obj_1422c60f0 : BaseA_1422c60f0, BaseB_1422c60f0 {};

typedef void (Obj_1422c60f0::*Method_1422c60f0)(int32_t&, int32_t, int32_t);
extern "C" Method_1422c60f0 DAT_146581550;
extern "C" CheckResult_1422c60f0* FUN_142087060(const Value_1422c60f0* self, CheckResult_1422c60f0* outRet, int32_t* outVal);

struct CallState_1422c60f0 {
    VM_1422c60f0& vm;
    Value_1422c60f0& result;
    int32_t resVal;
    uint32_t pad14;
    int32_t a1;
    uint32_t pad1c;
    int32_t a2;
    CallState_1422c60f0(VM_1422c60f0& v, Value_1422c60f0& r) : vm(v), result(r), resVal(0), a1(0) {}
    ~CallState_1422c60f0() {
        if (!vm.exception) {
            result.SetSInt32(resVal);
        }
    }
};

// Dispatches a 2-argument Scaleform AS3 method returning a 32-bit integer.
// src: PC_PDB_2019 0x1422c60f0
void Func_1422c60f0(
    const void* ti,
    VM_1422c60f0& vm,
    const Value_1422c60f0& selfVal,
    Value_1422c60f0& result,
    uint32_t argc,
    const Value_1422c60f0* argv)
{
    (void)ti;
    Obj_1422c60f0* obj = reinterpret_cast<Obj_1422c60f0*>(selfVal.value.raw0);
    CallState_1422c60f0 st(vm, result);
    if (argc > 0) {
        CheckResult_1422c60f0 cr;
        FUN_142087060(&argv[0], &cr, &st.a1);
    }
    st.a2 = 0x7fffffff;
    if (!vm.exception) {
        if (argc > 1) {
            CheckResult_1422c60f0 cr;
            FUN_142087060(&argv[1], &cr, &st.a2);
        }
        if (!vm.exception) {
            (obj->*DAT_146581550)(st.resVal, st.a1, st.a2);
        }
    }
}
}   // namespace f4m_1422c60f0

// @f4 0x1422c61f0
namespace f4m_1422c61f0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct VU_1422c61f0 {
    union {
        bool VVal;
        uint64_t raw;
    };
    uint64_t hi;
    VU_1422c61f0() {}
    explicit VU_1422c61f0(bool v) : VVal(v) {}
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c61f0 value;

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
        value = VU_1422c61f0(v);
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

struct ThunkInfo_1422c61f0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c61f0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c61f0 {
    void (*fn)(void*, bool&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c61f0 DAT_1465814a0;

static inline Scaleform::GFx::AS3::Value GetDef1_1422c61f0() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2_1422c61f0() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_1422c61f0(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c61f0 {
    VM_1422c61f0* vm;
    Scaleform::GFx::AS3::Value* result;
    bool arg;

    UnboxArgV0_1422c61f0(VM_1422c61f0& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r), arg(false) {}
    ~UnboxArgV0_1422c61f0() {
        if (!vm->ExceptionThrown) {
            result->SetRet(arg);
        }
    }
};

struct UnboxArgV2_1422c61f0 : public UnboxArgV0_1422c61f0 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2_1422c61f0(VM_1422c61f0& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0_1422c61f0(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair_1422c61f0 {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair_1422c61f0(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c61f0
void FUN_1422c61f0(
    const void*,
    VM_1422c61f0& vm,
    const ThunkInfo_1422c61f0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair_1422c61f0 defs(PassRef_1422c61f0(GetDef1_1422c61f0()), PassRef_1422c61f0(GetDef2_1422c61f0()));
    UnboxArgV2_1422c61f0 args(vm, result, argc, argv, defs.d1, defs.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_1465814a0.adj;
        DAT_1465814a0.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace f4m_1422c61f0

// @f4 0x1422c6480
namespace f4m_1422c6480 {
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

struct Obj_1422c6480 : public RefCountBaseGC<328> {};

struct VU_1422c6480 {
    uint64_t raw;
    uint64_t hi;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c6480 value;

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
extern "C" void FUN_142081560(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj_1422c6480* obj);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_1422c6480 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c6480 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c6480 {
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c6480>&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c6480 DAT_1465814d0;

static inline void AssignSPtr_1422c6480(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c6480> p) {
    FUN_142081560(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef1_1422c6480() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2_1422c6480() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_1422c6480(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c6480 {
    VM_1422c6480* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c6480> arg;

    UnboxArgV0_1422c6480(VM_1422c6480& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_1422c6480() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr_1422c6480(r, arg);
        }
    }
};

struct UnboxArgV2_1422c6480 : public UnboxArgV0_1422c6480 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2_1422c6480(VM_1422c6480& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0_1422c6480(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair_1422c6480 {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair_1422c6480(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c6480
void FUN_1422c6480(
    const void*,
    VM_1422c6480& vm,
    const ThunkInfo_1422c6480& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair_1422c6480 defs(PassRef_1422c6480(GetDef1_1422c6480()), PassRef_1422c6480(GetDef2_1422c6480()));
    UnboxArgV2_1422c6480 args(vm, result, argc, argv, defs.d1, defs.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_1465814d0.adj;
        DAT_1465814d0.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace f4m_1422c6480

// @f4 0x1422c6730
namespace f4m_1422c6730 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct VU_1422c6730 {
    union {
        bool VVal;
        uint64_t raw;
    };
    uint64_t hi;
    VU_1422c6730() {}
    explicit VU_1422c6730(bool v) : VVal(v) {}
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c6730 value;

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
        value = VU_1422c6730(v);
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

struct ThunkInfo_1422c6730 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c6730 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c6730 {
    void (*fn)(void*, bool&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c6730 DAT_1465812f0;

static inline Scaleform::GFx::AS3::Value GetDef1_1422c6730() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2_1422c6730() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_1422c6730(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c6730 {
    VM_1422c6730* vm;
    Scaleform::GFx::AS3::Value* result;
    bool arg;

    UnboxArgV0_1422c6730(VM_1422c6730& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r), arg(false) {}
    ~UnboxArgV0_1422c6730() {
        if (!vm->ExceptionThrown) {
            result->SetRet(arg);
        }
    }
};

struct UnboxArgV2_1422c6730 : public UnboxArgV0_1422c6730 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2_1422c6730(VM_1422c6730& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0_1422c6730(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair_1422c6730 {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair_1422c6730(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c6730
void FUN_1422c6730(
    const void*,
    VM_1422c6730& vm,
    const ThunkInfo_1422c6730& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair_1422c6730 defs(PassRef_1422c6730(GetDef1_1422c6730()), PassRef_1422c6730(GetDef2_1422c6730()));
    UnboxArgV2_1422c6730 args(vm, result, argc, argv, defs.d1, defs.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_1465812f0.adj;
        DAT_1465812f0.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace f4m_1422c6730

// @f4 0x1422c6b90
namespace f4m_1422c6b90 {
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

struct Obj_1422c6b90 : public RefCountBaseGC<328> {};

struct VU_1422c6b90 {
    uint64_t raw;
    uint64_t hi;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c6b90 value;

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
extern "C" void FUN_142081560(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj_1422c6b90* obj);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_1422c6b90 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c6b90 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c6b90 {
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c6b90>&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c6b90 DAT_146581310;

static inline void AssignSPtr_1422c6b90(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c6b90> p) {
    FUN_142081560(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef1_1422c6b90() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2_1422c6b90() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_1422c6b90(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c6b90 {
    VM_1422c6b90* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c6b90> arg;

    UnboxArgV0_1422c6b90(VM_1422c6b90& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_1422c6b90() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr_1422c6b90(r, arg);
        }
    }
};

struct UnboxArgV2_1422c6b90 : public UnboxArgV0_1422c6b90 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2_1422c6b90(VM_1422c6b90& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0_1422c6b90(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair_1422c6b90 {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair_1422c6b90(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c6b90
void FUN_1422c6b90(
    const void*,
    VM_1422c6b90& vm,
    const ThunkInfo_1422c6b90& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair_1422c6b90 defs(PassRef_1422c6b90(GetDef1_1422c6b90()), PassRef_1422c6b90(GetDef2_1422c6b90()));
    UnboxArgV2_1422c6b90 args(vm, result, argc, argv, defs.d1, defs.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_146581310.adj;
        DAT_146581310.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace f4m_1422c6b90

// @f4 0x1422c6ea0
namespace f4m_1422c6ea0 {
struct Value_1422c6ea0;
struct CheckResult_1422c6ea0 { bool result; };

extern const Value_1422c6ea0& FUN_1420ae1d0();
extern void FUN_14207db50(const Value_1422c6ea0* v);
extern void FUN_14207dae0(const Value_1422c6ea0* v);
extern void FUN_1420c6b30(Value_1422c6ea0* v);
extern void FUN_1420c6890(Value_1422c6ea0* v);
extern CheckResult_1422c6ea0* FUN_142087060(const Value_1422c6ea0* val, CheckResult_1422c6ea0* cr, int32_t& out);

struct VU_1422c6ea0 {
    union {
        int32_t vint;
        struct { void* p1; void* p2; } vptr;
    };
    __forceinline VU_1422c6ea0() {}
    __forceinline VU_1422c6ea0(int32_t v) : vint(v) {}
};

struct Value_1422c6ea0 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_1422c6ea0 value;

    __forceinline bool IsWeakRef() const { return (flags & 0x200u) == 0x200u; }
    __forceinline Value_1422c6ea0(const Value_1422c6ea0& o)
        : flags(o.flags), bonus(o.bonus), value(o.value) {
        if ((int)(o.flags & 0x1Fu) > 9) {
            if (o.IsWeakRef()) {
                FUN_14207db50(&o);
            } else {
                FUN_14207dae0(&o);
            }
        }
    }
    __forceinline ~Value_1422c6ea0() {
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
        value = VU_1422c6ea0(v);
    }
};

struct DefArgs_1422c6ea0 {
    Value_1422c6ea0 d1;
    int32_t d2;
    __forceinline DefArgs_1422c6ea0(const Value_1422c6ea0& a, int32_t b) : d1(a), d2(b) {}
};

struct VM_1422c6ea0 { uint8_t unk00[0xA8]; bool handleException; };
struct BaseA_1422c6ea0 { uint64_t a; };
struct BaseB_1422c6ea0 { uint64_t b; };
struct Target_1422c6ea0 : BaseA_1422c6ea0, BaseB_1422c6ea0 {};
typedef void (Target_1422c6ea0::*MethodPtr_1422c6ea0)(int32_t&, const Value_1422c6ea0&, int32_t);
extern MethodPtr_1422c6ea0 DAT_1465813d0;

struct UnboxBase_1422c6ea0 {
    VM_1422c6ea0* vm; Value_1422c6ea0* result; int32_t r;
    __forceinline UnboxBase_1422c6ea0(VM_1422c6ea0& v, Value_1422c6ea0& res) : vm(&v), result(&res), r(0) {}
    __forceinline ~UnboxBase_1422c6ea0() {
        if (!vm->handleException) { result->AssignUnsafe(r); }
    }
};
struct UnboxArgV1_1422c6ea0 : UnboxBase_1422c6ea0 {
    const Value_1422c6ea0* a1;
    __forceinline UnboxArgV1_1422c6ea0(VM_1422c6ea0& v, Value_1422c6ea0& res, uint32_t argc, const Value_1422c6ea0* argv, const Value_1422c6ea0& d1)
        : UnboxBase_1422c6ea0(v, res), a1(argc > 0 ? &argv[0] : &d1) {}
};
struct UnboxArgV2_1422c6ea0 : UnboxArgV1_1422c6ea0 {
    int32_t a2;
    __forceinline UnboxArgV2_1422c6ea0(VM_1422c6ea0& v, Value_1422c6ea0& res, uint32_t argc, const Value_1422c6ea0* argv, const DefArgs_1422c6ea0& defs)
        : UnboxArgV1_1422c6ea0(v, res, argc, argv, defs.d1), a2(defs.d2) {
        if (!v.handleException && argc > 1) {
            CheckResult_1422c6ea0 cr;
            FUN_142087060(&argv[1], &cr, a2);
        }
    }
};
struct ThunkInfo_1422c6ea0 {};
struct ThunkFunc2_1422c6ea0 {
    static void Func(const ThunkInfo_1422c6ea0& ti, VM_1422c6ea0& vm, const Value_1422c6ea0& _this, Value_1422c6ea0& result, uint32_t argc, const Value_1422c6ea0* argv);
};
// src: PC_PDB_2019 0x1422c6ea0
void ThunkFunc2_1422c6ea0::Func(const ThunkInfo_1422c6ea0& ti, VM_1422c6ea0& vm, const Value_1422c6ea0& _this, Value_1422c6ea0& result, uint32_t argc, const Value_1422c6ea0* argv) {
    Target_1422c6ea0* obj = (Target_1422c6ea0*)_this.value.vptr.p1;
    DefArgs_1422c6ea0 defs(Value_1422c6ea0(FUN_1420ae1d0()), 0);
    UnboxArgV2_1422c6ea0 args(vm, result, argc, argv, defs);
    if (!vm.handleException) {
        (obj->*DAT_1465813d0)(args.r, *args.a1, args.a2);
    }
}
}   // namespace f4m_1422c6ea0
