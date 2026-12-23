// src/f4staging/f4blk_142180000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14218d0d0
namespace f4m_14218d0d0 {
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

struct Obj_14218d0d0 : public RefCountBaseGC<328> {};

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
extern "C" void FUN_142081560(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj_14218d0d0* obj);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_14218d0d0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_14218d0d0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_14218d0d0 {
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_14218d0d0>&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_14218d0d0 DAT_14657dcc0;

static inline void AssignSPtr_14218d0d0(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_14218d0d0> p) {
    FUN_142081560(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef_14218d0d0() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}

static inline const Scaleform::GFx::AS3::Value& PassRef_14218d0d0(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_14218d0d0 {
    VM_14218d0d0* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_14218d0d0> arg;

    UnboxArgV0_14218d0d0(VM_14218d0d0& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_14218d0d0() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr_14218d0d0(r, arg);
        }
    }
};

struct UnboxArgV1_14218d0d0 : public UnboxArgV0_14218d0d0 {
    const Scaleform::GFx::AS3::Value* v1;

    UnboxArgV1_14218d0d0(VM_14218d0d0& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& def)
        : UnboxArgV0_14218d0d0(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x14218d0d0
void FUN_14218d0d0(
    const void*,
    VM_14218d0d0& vm,
    const ThunkInfo_14218d0d0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    Scaleform::GFx::AS3::Value defVal(PassRef_14218d0d0(GetDef_14218d0d0()));
    UnboxArgV1_14218d0d0 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657dcc0.adj;
        DAT_14657dcc0.fn(self, args.arg, *args.v1);
    }
}
}   // namespace f4m_14218d0d0

// @f4 0x14218d2b0
namespace f4m_14218d2b0 {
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

struct Obj_14218d2b0 : public RefCountBaseGC<328> {};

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
extern "C" void FUN_142081560(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj_14218d2b0* obj);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_14218d2b0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_14218d2b0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_14218d2b0 {
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_14218d2b0>&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_14218d2b0 DAT_14657dcd0;

static inline void AssignSPtr_14218d2b0(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_14218d2b0> p) {
    FUN_142081560(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef_14218d2b0() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}

static inline const Scaleform::GFx::AS3::Value& PassRef_14218d2b0(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_14218d2b0 {
    VM_14218d2b0* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_14218d2b0> arg;

    UnboxArgV0_14218d2b0(VM_14218d2b0& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_14218d2b0() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr_14218d2b0(r, arg);
        }
    }
};

struct UnboxArgV1_14218d2b0 : public UnboxArgV0_14218d2b0 {
    const Scaleform::GFx::AS3::Value* v1;

    UnboxArgV1_14218d2b0(VM_14218d2b0& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& def)
        : UnboxArgV0_14218d2b0(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x14218d2b0
void FUN_14218d2b0(
    const void*,
    VM_14218d2b0& vm,
    const ThunkInfo_14218d2b0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    Scaleform::GFx::AS3::Value defVal(PassRef_14218d2b0(GetDef_14218d2b0()));
    UnboxArgV1_14218d2b0 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657dcd0.adj;
        DAT_14657dcd0.fn(self, args.arg, *args.v1);
    }
}
}   // namespace f4m_14218d2b0

// @f4 0x14218d490
namespace f4m_14218d490 {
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

struct Obj_14218d490 : public RefCountBaseGC<328> {};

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
extern "C" void FUN_142081560(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj_14218d490* obj);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_14218d490 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_14218d490 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_14218d490 {
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_14218d490>&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_14218d490 DAT_14657dcf0;

static inline void AssignSPtr_14218d490(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_14218d490> p) {
    FUN_142081560(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef_14218d490() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}

static inline const Scaleform::GFx::AS3::Value& PassRef_14218d490(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_14218d490 {
    VM_14218d490* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_14218d490> arg;

    UnboxArgV0_14218d490(VM_14218d490& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_14218d490() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr_14218d490(r, arg);
        }
    }
};

struct UnboxArgV1_14218d490 : public UnboxArgV0_14218d490 {
    const Scaleform::GFx::AS3::Value* v1;

    UnboxArgV1_14218d490(VM_14218d490& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& def)
        : UnboxArgV0_14218d490(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x14218d490
void FUN_14218d490(
    const void*,
    VM_14218d490& vm,
    const ThunkInfo_14218d490& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    Scaleform::GFx::AS3::Value defVal(PassRef_14218d490(GetDef_14218d490()));
    UnboxArgV1_14218d490 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657dcf0.adj;
        DAT_14657dcf0.fn(self, args.arg, *args.v1);
    }
}
}   // namespace f4m_14218d490

// @f4 0x14218d670
namespace f4m_14218d670 {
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

struct Obj_14218d670 : public RefCountBaseGC<328> {};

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
extern "C" void FUN_142081560(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj_14218d670* obj);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_14218d670 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_14218d670 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_14218d670 {
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_14218d670>&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_14218d670 DAT_14657de50;

static inline void AssignSPtr_14218d670(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_14218d670> p) {
    FUN_142081560(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef_14218d670() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}

static inline const Scaleform::GFx::AS3::Value& PassRef_14218d670(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_14218d670 {
    VM_14218d670* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_14218d670> arg;

    UnboxArgV0_14218d670(VM_14218d670& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_14218d670() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr_14218d670(r, arg);
        }
    }
};

struct UnboxArgV1_14218d670 : public UnboxArgV0_14218d670 {
    const Scaleform::GFx::AS3::Value* v1;

    UnboxArgV1_14218d670(VM_14218d670& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& def)
        : UnboxArgV0_14218d670(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x14218d670
void FUN_14218d670(
    const void*,
    VM_14218d670& vm,
    const ThunkInfo_14218d670& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    Scaleform::GFx::AS3::Value defVal(PassRef_14218d670(GetDef_14218d670()));
    UnboxArgV1_14218d670 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657de50.adj;
        DAT_14657de50.fn(self, args.arg, *args.v1);
    }
}
}   // namespace f4m_14218d670

// @f4 0x14218d850
namespace f4m_14218d850 {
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

struct Obj_14218d850 : public RefCountBaseGC<328> {};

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
extern "C" void FUN_142081560(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj_14218d850* obj);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_14218d850 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_14218d850 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_14218d850 {
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_14218d850>&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_14218d850 DAT_14657de60;

static inline void AssignSPtr_14218d850(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_14218d850> p) {
    FUN_142081560(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef_14218d850() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}

static inline const Scaleform::GFx::AS3::Value& PassRef_14218d850(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_14218d850 {
    VM_14218d850* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_14218d850> arg;

    UnboxArgV0_14218d850(VM_14218d850& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_14218d850() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr_14218d850(r, arg);
        }
    }
};

struct UnboxArgV1_14218d850 : public UnboxArgV0_14218d850 {
    const Scaleform::GFx::AS3::Value* v1;

    UnboxArgV1_14218d850(VM_14218d850& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& def)
        : UnboxArgV0_14218d850(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x14218d850
void FUN_14218d850(
    const void*,
    VM_14218d850& vm,
    const ThunkInfo_14218d850& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    Scaleform::GFx::AS3::Value defVal(PassRef_14218d850(GetDef_14218d850()));
    UnboxArgV1_14218d850 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657de60.adj;
        DAT_14657de60.fn(self, args.arg, *args.v1);
    }
}
}   // namespace f4m_14218d850

// @f4 0x14218da30
namespace f4m_14218da30 {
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

struct Obj_14218da30 : public RefCountBaseGC<328> {};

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
extern "C" void FUN_142081560(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj_14218da30* obj);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_14218da30 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_14218da30 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_14218da30 {
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_14218da30>&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_14218da30 DAT_14657de80;

static inline void AssignSPtr_14218da30(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_14218da30> p) {
    FUN_142081560(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef_14218da30() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}

static inline const Scaleform::GFx::AS3::Value& PassRef_14218da30(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_14218da30 {
    VM_14218da30* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_14218da30> arg;

    UnboxArgV0_14218da30(VM_14218da30& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_14218da30() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr_14218da30(r, arg);
        }
    }
};

struct UnboxArgV1_14218da30 : public UnboxArgV0_14218da30 {
    const Scaleform::GFx::AS3::Value* v1;

    UnboxArgV1_14218da30(VM_14218da30& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& def)
        : UnboxArgV0_14218da30(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x14218da30
void FUN_14218da30(
    const void*,
    VM_14218da30& vm,
    const ThunkInfo_14218da30& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    Scaleform::GFx::AS3::Value defVal(PassRef_14218da30(GetDef_14218da30()));
    UnboxArgV1_14218da30 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657de80.adj;
        DAT_14657de80.fn(self, args.arg, *args.v1);
    }
}
}   // namespace f4m_14218da30

// @f4 0x14218dc10
namespace f4m_14218dc10 {
struct AS3Value_14218dc10;

extern "C" {
void FUN_14207db50(const AS3Value_14218dc10* v);
void FUN_14207dae0(const AS3Value_14218dc10* v);
void FUN_1420c6b30(AS3Value_14218dc10* v);
void FUN_1420c6890(AS3Value_14218dc10* v);
const AS3Value_14218dc10& FUN_1420ae1d0();
}

struct VU_14218dc10 {
    uint64_t lo;
    uint64_t hi;
};

struct AS3Value_14218dc10 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_14218dc10 value;

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    AS3Value_14218dc10(const AS3Value_14218dc10& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        if (other.GetKind() > kVTableIndClosure) {
            if (other.IsWeakRef()) {
                FUN_14207db50(&other);
            } else {
                FUN_14207dae0(&other);
            }
        }
    }
    ~AS3Value_14218dc10();
};

AS3Value_14218dc10::~AS3Value_14218dc10() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            FUN_1420c6b30(this);
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_14218dc10 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_14218dc10 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_14218dc10 {
    void (*fn)(void*, AS3Value_14218dc10&, const AS3Value_14218dc10&);
    int32_t adj;
};

extern "C" MemberFnPtr_14218dc10 DAT_14657de90;

static inline AS3Value_14218dc10 GetDef_14218dc10() {
    return FUN_1420ae1d0();
}

static inline const AS3Value_14218dc10& PassRef_14218dc10(const AS3Value_14218dc10& v) {
    return v;
}

struct UnboxArgV0_14218dc10 {
    VM_14218dc10* vm;
    AS3Value_14218dc10* result;

    UnboxArgV0_14218dc10(VM_14218dc10& v, AS3Value_14218dc10& r) : vm(&v), result(&r) {}
};

struct UnboxArgV1_14218dc10 : public UnboxArgV0_14218dc10 {
    const AS3Value_14218dc10* v1;

    UnboxArgV1_14218dc10(VM_14218dc10& vm, AS3Value_14218dc10& r, uint32_t argc, const AS3Value_14218dc10* argv, const AS3Value_14218dc10& def)
        : UnboxArgV0_14218dc10(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x14218dc10
void FUN_14218dc10(
    const void*,
    VM_14218dc10& vm,
    const ThunkInfo_14218dc10& ti,
    AS3Value_14218dc10& result,
    uint32_t argc,
    const AS3Value_14218dc10* argv
) {
    void* obj = ti.obj;
    AS3Value_14218dc10 defVal(PassRef_14218dc10(GetDef_14218dc10()));
    UnboxArgV1_14218dc10 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657de90.adj;
        DAT_14657de90.fn(self, *args.result, *args.v1);
    }
}
}   // namespace f4m_14218dc10

// @f4 0x14218dd50
namespace f4m_14218dd50 {
struct AS3Value_14218dd50;

extern "C" {
void FUN_14207db50(const AS3Value_14218dd50* v);
void FUN_14207dae0(const AS3Value_14218dd50* v);
void FUN_1420c6b30(AS3Value_14218dd50* v);
void FUN_1420c6890(AS3Value_14218dd50* v);
const AS3Value_14218dd50& FUN_1420ae1d0();
}

struct VU_14218dd50 {
    uint64_t lo;
    uint64_t hi;
};

struct AS3Value_14218dd50 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_14218dd50 value;

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    AS3Value_14218dd50(const AS3Value_14218dd50& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        if (other.GetKind() > kVTableIndClosure) {
            if (other.IsWeakRef()) {
                FUN_14207db50(&other);
            } else {
                FUN_14207dae0(&other);
            }
        }
    }
    ~AS3Value_14218dd50();
};

AS3Value_14218dd50::~AS3Value_14218dd50() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            FUN_1420c6b30(this);
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_14218dd50 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_14218dd50 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_14218dd50 {
    void (*fn)(void*, AS3Value_14218dd50&, const AS3Value_14218dd50&);
    int32_t adj;
};

extern "C" MemberFnPtr_14218dd50 DAT_14657dea0;

static inline AS3Value_14218dd50 GetDef_14218dd50() {
    return FUN_1420ae1d0();
}

static inline const AS3Value_14218dd50& PassRef_14218dd50(const AS3Value_14218dd50& v) {
    return v;
}

struct UnboxArgV0_14218dd50 {
    VM_14218dd50* vm;
    AS3Value_14218dd50* result;

    UnboxArgV0_14218dd50(VM_14218dd50& v, AS3Value_14218dd50& r) : vm(&v), result(&r) {}
};

struct UnboxArgV1_14218dd50 : public UnboxArgV0_14218dd50 {
    const AS3Value_14218dd50* v1;

    UnboxArgV1_14218dd50(VM_14218dd50& vm, AS3Value_14218dd50& r, uint32_t argc, const AS3Value_14218dd50* argv, const AS3Value_14218dd50& def)
        : UnboxArgV0_14218dd50(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x14218dd50
void FUN_14218dd50(
    const void*,
    VM_14218dd50& vm,
    const ThunkInfo_14218dd50& ti,
    AS3Value_14218dd50& result,
    uint32_t argc,
    const AS3Value_14218dd50* argv
) {
    void* obj = ti.obj;
    AS3Value_14218dd50 defVal(PassRef_14218dd50(GetDef_14218dd50()));
    UnboxArgV1_14218dd50 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657dea0.adj;
        DAT_14657dea0.fn(self, *args.result, *args.v1);
    }
}
}   // namespace f4m_14218dd50

// @f4 0x14218de90
namespace f4m_14218de90 {
struct AS3Value_14218de90;

extern "C" {
void FUN_14207db50(const AS3Value_14218de90* v);
void FUN_14207dae0(const AS3Value_14218de90* v);
void FUN_1420c6b30(AS3Value_14218de90* v);
void FUN_1420c6890(AS3Value_14218de90* v);
const AS3Value_14218de90& FUN_1420ae1d0();
}

struct VU_14218de90 {
    uint64_t lo;
    uint64_t hi;
};

struct AS3Value_14218de90 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_14218de90 value;

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    AS3Value_14218de90(const AS3Value_14218de90& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        if (other.GetKind() > kVTableIndClosure) {
            if (other.IsWeakRef()) {
                FUN_14207db50(&other);
            } else {
                FUN_14207dae0(&other);
            }
        }
    }
    ~AS3Value_14218de90();
};

AS3Value_14218de90::~AS3Value_14218de90() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            FUN_1420c6b30(this);
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_14218de90 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_14218de90 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_14218de90 {
    void (*fn)(void*, AS3Value_14218de90&, const AS3Value_14218de90&);
    int32_t adj;
};

extern "C" MemberFnPtr_14218de90 DAT_14657deb0;

static inline AS3Value_14218de90 GetDef_14218de90() {
    return FUN_1420ae1d0();
}

static inline const AS3Value_14218de90& PassRef_14218de90(const AS3Value_14218de90& v) {
    return v;
}

struct UnboxArgV0_14218de90 {
    VM_14218de90* vm;
    AS3Value_14218de90* result;

    UnboxArgV0_14218de90(VM_14218de90& v, AS3Value_14218de90& r) : vm(&v), result(&r) {}
};

struct UnboxArgV1_14218de90 : public UnboxArgV0_14218de90 {
    const AS3Value_14218de90* v1;

    UnboxArgV1_14218de90(VM_14218de90& vm, AS3Value_14218de90& r, uint32_t argc, const AS3Value_14218de90* argv, const AS3Value_14218de90& def)
        : UnboxArgV0_14218de90(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x14218de90
void FUN_14218de90(
    const void*,
    VM_14218de90& vm,
    const ThunkInfo_14218de90& ti,
    AS3Value_14218de90& result,
    uint32_t argc,
    const AS3Value_14218de90* argv
) {
    void* obj = ti.obj;
    AS3Value_14218de90 defVal(PassRef_14218de90(GetDef_14218de90()));
    UnboxArgV1_14218de90 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657deb0.adj;
        DAT_14657deb0.fn(self, *args.result, *args.v1);
    }
}
}   // namespace f4m_14218de90

// @f4 0x14218dfd0
namespace f4m_14218dfd0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct VU_14218dfd0 {
    union {
        bool VBool;
        uint64_t raw;
    };
    uint64_t hi;
    VU_14218dfd0() {}
    explicit VU_14218dfd0(bool b) : VBool(b) {}
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_14218dfd0 value;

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
        value = VU_14218dfd0(b);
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

struct ThunkInfo_14218dfd0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_14218dfd0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_14218dfd0 {
    void (*fn)(void*, bool&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_14218dfd0 DAT_14657dd30;

static inline Scaleform::GFx::AS3::Value GetDef_14218dfd0() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_14218dfd0(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_14218dfd0 {
    VM_14218dfd0* vm;
    Scaleform::GFx::AS3::Value* result;
    bool arg;

    UnboxArgV0_14218dfd0(VM_14218dfd0& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r), arg(false) {}
    ~UnboxArgV0_14218dfd0() {
        if (!vm->ExceptionThrown) {
            result->SetBool(arg);
        }
    }
};

struct UnboxArgV1_14218dfd0 : public UnboxArgV0_14218dfd0 {
    const Scaleform::GFx::AS3::Value* v1;

    UnboxArgV1_14218dfd0(VM_14218dfd0& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& def)
        : UnboxArgV0_14218dfd0(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x14218dfd0
void FUN_14218dfd0(
    const void*,
    VM_14218dfd0& vm,
    const ThunkInfo_14218dfd0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    Scaleform::GFx::AS3::Value defVal(PassRef_14218dfd0(GetDef_14218dfd0()));
    UnboxArgV1_14218dfd0 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657dd30.adj;
        DAT_14657dd30.fn(self, args.arg, *args.v1);
    }
}
}   // namespace f4m_14218dfd0
