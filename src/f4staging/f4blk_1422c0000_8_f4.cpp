// src/f4staging/f4blk_1422c0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422c80f0
namespace f4m_1422c80f0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct VU_1422c80f0 {
    union {
        bool VVal;
        uint64_t raw;
    };
    uint64_t hi;
    VU_1422c80f0() {}
    explicit VU_1422c80f0(bool v) : VVal(v) {}
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c80f0 value;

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
        value = VU_1422c80f0(v);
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

struct ThunkInfo_1422c80f0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c80f0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c80f0 {
    void (*fn)(void*, bool&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c80f0 DAT_146581610;

static inline Scaleform::GFx::AS3::Value GetDef1_1422c80f0() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2_1422c80f0() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_1422c80f0(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c80f0 {
    VM_1422c80f0* vm;
    Scaleform::GFx::AS3::Value* result;
    bool arg;

    UnboxArgV0_1422c80f0(VM_1422c80f0& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r), arg(false) {}
    ~UnboxArgV0_1422c80f0() {
        if (!vm->ExceptionThrown) {
            result->SetRet(arg);
        }
    }
};

struct UnboxArgV2_1422c80f0 : public UnboxArgV0_1422c80f0 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2_1422c80f0(VM_1422c80f0& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0_1422c80f0(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair_1422c80f0 {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair_1422c80f0(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c80f0
void FUN_1422c80f0(
    const void*,
    VM_1422c80f0& vm,
    const ThunkInfo_1422c80f0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair_1422c80f0 defs(PassRef_1422c80f0(GetDef1_1422c80f0()), PassRef_1422c80f0(GetDef2_1422c80f0()));
    UnboxArgV2_1422c80f0 args(vm, result, argc, argv, defs.d1, defs.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_146581610.adj;
        DAT_146581610.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace f4m_1422c80f0

// @f4 0x1422c8380
namespace f4m_1422c8380 {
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

struct Obj_1422c8380 : public RefCountBaseGC<328> {};

struct VU_1422c8380 {
    uint64_t raw;
    uint64_t hi;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c8380 value;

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
extern "C" void FUN_142081560(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj_1422c8380* obj);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_1422c8380 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c8380 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c8380 {
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c8380>&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c8380 DAT_146581640;

static inline void AssignSPtr_1422c8380(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c8380> p) {
    FUN_142081560(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef1_1422c8380() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2_1422c8380() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_1422c8380(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c8380 {
    VM_1422c8380* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c8380> arg;

    UnboxArgV0_1422c8380(VM_1422c8380& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_1422c8380() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr_1422c8380(r, arg);
        }
    }
};

struct UnboxArgV2_1422c8380 : public UnboxArgV0_1422c8380 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2_1422c8380(VM_1422c8380& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0_1422c8380(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair_1422c8380 {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair_1422c8380(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c8380
void FUN_1422c8380(
    const void*,
    VM_1422c8380& vm,
    const ThunkInfo_1422c8380& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair_1422c8380 defs(PassRef_1422c8380(GetDef1_1422c8380()), PassRef_1422c8380(GetDef2_1422c8380()));
    UnboxArgV2_1422c8380 args(vm, result, argc, argv, defs.d1, defs.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_146581640.adj;
        DAT_146581640.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace f4m_1422c8380
