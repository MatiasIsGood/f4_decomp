// src/f4staging/f4blk_1422c0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422c3150
namespace f4m_1422c3150 {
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

struct Obj_1422c3150 : public RefCountBaseGC<328> {};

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
extern "C" void FUN_142081560(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj_1422c3150* obj);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_1422c3150 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c3150 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c3150 {
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c3150>&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c3150 DAT_146581520;

static inline void AssignSPtr_1422c3150(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c3150> p) {
    FUN_142081560(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef_1422c3150() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}

static inline const Scaleform::GFx::AS3::Value& PassRef_1422c3150(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c3150 {
    VM_1422c3150* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c3150> arg;

    UnboxArgV0_1422c3150(VM_1422c3150& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_1422c3150() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr_1422c3150(r, arg);
        }
    }
};

struct UnboxArgV1_1422c3150 : public UnboxArgV0_1422c3150 {
    const Scaleform::GFx::AS3::Value* v1;

    UnboxArgV1_1422c3150(VM_1422c3150& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& def)
        : UnboxArgV0_1422c3150(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x1422c3150
void FUN_1422c3150(
    const void*,
    VM_1422c3150& vm,
    const ThunkInfo_1422c3150& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    Scaleform::GFx::AS3::Value defVal(PassRef_1422c3150(GetDef_1422c3150()));
    UnboxArgV1_1422c3150 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_146581520.adj;
        DAT_146581520.fn(self, args.arg, *args.v1);
    }
}
}   // namespace f4m_1422c3150

// @f4 0x1422c3330
namespace f4m_1422c3330 {
struct ASStringNode_1422c3330;
struct ASString_1422c3330;
struct AS3Value_1422c3330;

extern "C" {
ASStringNode_1422c3330* FUN_1421abe60(void* mgr, const char* s, size_t len, uint32_t flags);
void FUN_1421aca00(ASStringNode_1422c3330* node);
struct CheckResult_1422c3330 { bool ok; };
CheckResult_1422c3330* FUN_142087920(const AS3Value_1422c3330* self, CheckResult_1422c3330* out, ASString_1422c3330& res);
void FUN_142081480(AS3Value_1422c3330* self, const ASString_1422c3330& s);
extern uint8_t DAT_142c5aa80;
}

struct ASStringManager_1422c3330 {
    uint8_t unk00[0x40];
    uint8_t emptyNode[0x28];
    uint8_t nullNode[0x28];
};

struct ASStringNode_1422c3330 {
    uint8_t unk00[0x08];
    ASStringManager_1422c3330* pManager;
    uint8_t unk10[0x08];
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            FUN_1421aca00(this);
        }
    }
};

struct ASString_1422c3330 {
    ASStringNode_1422c3330* pNode;

    ASString_1422c3330(ASStringNode_1422c3330* n) : pNode(n) {
        pNode->AddRef();
    }
    ASString_1422c3330(const ASString_1422c3330& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    ~ASString_1422c3330() {
        pNode->Release();
    }
    void AssignNode(ASStringNode_1422c3330* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

struct AS3Value_1422c3330 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k >= 12 && k <= 15) || k == 10) && ValLo == 0;
    }
};

struct StringManagerHolder_1422c3330 {
    uint8_t unk00[0x208];
    ASStringManager_1422c3330* mgr;
};

struct VM_1422c3330 {
    uint8_t unk00[0x10];
    StringManagerHolder_1422c3330* holder;
    uint8_t unk18[0x90];
    bool ExceptionThrown;

    ASStringManager_1422c3330* GetStringManager() const { return holder->mgr; }
};

struct ThunkInfo_1422c3330 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_1422c3330 {
    void (*fn)(void*, ASString_1422c3330&, const ASString_1422c3330&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c3330 DAT_1465812e0;

struct UnboxArgV0_1422c3330 {
    VM_1422c3330* vm;
    AS3Value_1422c3330* result;
    ASString_1422c3330 arg;

    UnboxArgV0_1422c3330(VM_1422c3330& v, AS3Value_1422c3330& r)
        : vm(&v), result(&r), arg(reinterpret_cast<ASStringNode_1422c3330*>(vm->holder->mgr->emptyNode)) {}
    ~UnboxArgV0_1422c3330() {
        if (!vm->ExceptionThrown) {
            FUN_142081480(result, arg);
        }
    }
};

struct UnboxArgV1_1422c3330 : public UnboxArgV0_1422c3330 {
    ASString_1422c3330 v1;

    UnboxArgV1_1422c3330(VM_1422c3330& vm, AS3Value_1422c3330& r, uint32_t argc, const AS3Value_1422c3330* argv, const ASString_1422c3330& def)
        : UnboxArgV0_1422c3330(vm, r), v1(def) {
        if (argc > 0) {
            if (argv[0].IsNull()) {
                ASStringNode_1422c3330* nn = reinterpret_cast<ASStringNode_1422c3330*>(v1.pNode->pManager->nullNode);
                v1.AssignNode(nn);
            } else {
                CheckResult_1422c3330 cr;
                FUN_142087920(&argv[0], &cr, v1);
            }
        }
    }
};

struct ASStringDef_1422c3330 {
    ASStringNode_1422c3330* pNode;

    explicit ASStringDef_1422c3330(ASStringNode_1422c3330* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            FUN_1421aca00(pNode);
        }
    }
    ~ASStringDef_1422c3330() {
        pNode->Release();
    }
};

// src: PC_PDB_2019 0x1422c3330
void FUN_1422c3330(
    const void*,
    VM_1422c3330& vm,
    const ThunkInfo_1422c3330& ti,
    AS3Value_1422c3330& result,
    uint32_t argc,
    const AS3Value_1422c3330* argv
) {
    void* obj = ti.obj;
    ASStringManager_1422c3330* sm = vm.GetStringManager();
    ASStringDef_1422c3330 defStr(FUN_1421abe60(sm, reinterpret_cast<const char*>(&DAT_142c5aa80), 1, 0));
    UnboxArgV1_1422c3330 args(vm, result, argc, argv, *reinterpret_cast<const ASString_1422c3330*>(&defStr));
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_1465812e0.adj;
        DAT_1465812e0.fn(self, args.arg, args.v1);
    }
}
}   // namespace f4m_1422c3330

// @f4 0x1422c3490
namespace f4m_1422c3490 {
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

struct Obj_1422c3490 : public RefCountBaseGC<328> {};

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
extern "C" void FUN_142081560(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj_1422c3490* obj);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_1422c3490 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c3490 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c3490 {
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c3490>&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c3490 DAT_1465813b0;

static inline void AssignSPtr_1422c3490(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c3490> p) {
    FUN_142081560(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef_1422c3490() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}

static inline const Scaleform::GFx::AS3::Value& PassRef_1422c3490(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c3490 {
    VM_1422c3490* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c3490> arg;

    UnboxArgV0_1422c3490(VM_1422c3490& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_1422c3490() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr_1422c3490(r, arg);
        }
    }
};

struct UnboxArgV1_1422c3490 : public UnboxArgV0_1422c3490 {
    const Scaleform::GFx::AS3::Value* v1;

    UnboxArgV1_1422c3490(VM_1422c3490& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& def)
        : UnboxArgV0_1422c3490(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x1422c3490
void FUN_1422c3490(
    const void*,
    VM_1422c3490& vm,
    const ThunkInfo_1422c3490& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    Scaleform::GFx::AS3::Value defVal(PassRef_1422c3490(GetDef_1422c3490()));
    UnboxArgV1_1422c3490 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_1465813b0.adj;
        DAT_1465813b0.fn(self, args.arg, *args.v1);
    }
}
}   // namespace f4m_1422c3490

// @f4 0x1422c3670
namespace f4m_1422c3670 {
struct ASStringNode_1422c3670;
struct ASString_1422c3670;
struct AS3Value_1422c3670;

extern "C" {
ASStringNode_1422c3670* FUN_1421abe60(void* mgr, const char* s, size_t len, uint32_t flags);
void FUN_1421aca00(ASStringNode_1422c3670* node);
struct CheckResult_1422c3670 { bool ok; };
CheckResult_1422c3670* FUN_142087920(const AS3Value_1422c3670* self, CheckResult_1422c3670* out, ASString_1422c3670& res);
void FUN_142081480(AS3Value_1422c3670* self, const ASString_1422c3670& s);
extern uint8_t DAT_142c5aa80;
}

struct ASStringManager_1422c3670 {
    uint8_t unk00[0x40];
    uint8_t emptyNode[0x28];
    uint8_t nullNode[0x28];
};

struct ASStringNode_1422c3670 {
    uint8_t unk00[0x08];
    ASStringManager_1422c3670* pManager;
    uint8_t unk10[0x08];
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            FUN_1421aca00(this);
        }
    }
};

struct ASString_1422c3670 {
    ASStringNode_1422c3670* pNode;

    ASString_1422c3670(ASStringNode_1422c3670* n) : pNode(n) {
        pNode->AddRef();
    }
    ASString_1422c3670(const ASString_1422c3670& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    ~ASString_1422c3670() {
        pNode->Release();
    }
    void AssignNode(ASStringNode_1422c3670* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

struct AS3Value_1422c3670 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k >= 12 && k <= 15) || k == 10) && ValLo == 0;
    }
};

struct StringManagerHolder_1422c3670 {
    uint8_t unk00[0x208];
    ASStringManager_1422c3670* mgr;
};

struct VM_1422c3670 {
    uint8_t unk00[0x10];
    StringManagerHolder_1422c3670* holder;
    uint8_t unk18[0x90];
    bool ExceptionThrown;

    ASStringManager_1422c3670* GetStringManager() const { return holder->mgr; }
};

struct ThunkInfo_1422c3670 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_1422c3670 {
    void (*fn)(void*, ASString_1422c3670&, const ASString_1422c3670&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c3670 DAT_1465815c0;

struct UnboxArgV0_1422c3670 {
    VM_1422c3670* vm;
    AS3Value_1422c3670* result;
    ASString_1422c3670 arg;

    UnboxArgV0_1422c3670(VM_1422c3670& v, AS3Value_1422c3670& r)
        : vm(&v), result(&r), arg(reinterpret_cast<ASStringNode_1422c3670*>(vm->holder->mgr->emptyNode)) {}
    ~UnboxArgV0_1422c3670() {
        if (!vm->ExceptionThrown) {
            FUN_142081480(result, arg);
        }
    }
};

struct UnboxArgV1_1422c3670 : public UnboxArgV0_1422c3670 {
    ASString_1422c3670 v1;

    UnboxArgV1_1422c3670(VM_1422c3670& vm, AS3Value_1422c3670& r, uint32_t argc, const AS3Value_1422c3670* argv, const ASString_1422c3670& def)
        : UnboxArgV0_1422c3670(vm, r), v1(def) {
        if (argc > 0) {
            if (argv[0].IsNull()) {
                ASStringNode_1422c3670* nn = reinterpret_cast<ASStringNode_1422c3670*>(v1.pNode->pManager->nullNode);
                v1.AssignNode(nn);
            } else {
                CheckResult_1422c3670 cr;
                FUN_142087920(&argv[0], &cr, v1);
            }
        }
    }
};

struct ASStringDef_1422c3670 {
    ASStringNode_1422c3670* pNode;

    explicit ASStringDef_1422c3670(ASStringNode_1422c3670* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            FUN_1421aca00(pNode);
        }
    }
    ~ASStringDef_1422c3670() {
        pNode->Release();
    }
};

// src: PC_PDB_2019 0x1422c3670
void FUN_1422c3670(
    const void*,
    VM_1422c3670& vm,
    const ThunkInfo_1422c3670& ti,
    AS3Value_1422c3670& result,
    uint32_t argc,
    const AS3Value_1422c3670* argv
) {
    void* obj = ti.obj;
    ASStringManager_1422c3670* sm = vm.GetStringManager();
    ASStringDef_1422c3670 defStr(FUN_1421abe60(sm, reinterpret_cast<const char*>(&DAT_142c5aa80), 1, 0));
    UnboxArgV1_1422c3670 args(vm, result, argc, argv, *reinterpret_cast<const ASString_1422c3670*>(&defStr));
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_1465815c0.adj;
        DAT_1465815c0.fn(self, args.arg, args.v1);
    }
}
}   // namespace f4m_1422c3670

// @f4 0x1422c37d0
namespace f4m_1422c37d0 {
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

struct Obj_1422c37d0 : public RefCountBaseGC<328> {};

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
extern "C" void FUN_142081560(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj_1422c37d0* obj);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_1422c37d0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c37d0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c37d0 {
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c37d0>&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c37d0 DAT_146581690;

static inline void AssignSPtr_1422c37d0(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c37d0> p) {
    FUN_142081560(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef_1422c37d0() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}

static inline const Scaleform::GFx::AS3::Value& PassRef_1422c37d0(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c37d0 {
    VM_1422c37d0* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c37d0> arg;

    UnboxArgV0_1422c37d0(VM_1422c37d0& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_1422c37d0() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr_1422c37d0(r, arg);
        }
    }
};

struct UnboxArgV1_1422c37d0 : public UnboxArgV0_1422c37d0 {
    const Scaleform::GFx::AS3::Value* v1;

    UnboxArgV1_1422c37d0(VM_1422c37d0& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& def)
        : UnboxArgV0_1422c37d0(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x1422c37d0
void FUN_1422c37d0(
    const void*,
    VM_1422c37d0& vm,
    const ThunkInfo_1422c37d0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    Scaleform::GFx::AS3::Value defVal(PassRef_1422c37d0(GetDef_1422c37d0()));
    UnboxArgV1_1422c37d0 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_146581690.adj;
        DAT_146581690.fn(self, args.arg, *args.v1);
    }
}
}   // namespace f4m_1422c37d0

// @f4 0x1422c39b0
namespace f4m_1422c39b0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct VU_1422c39b0 {
    union {
        bool VVal;
        uint64_t raw;
    };
    uint64_t hi;
    VU_1422c39b0() {}
    explicit VU_1422c39b0(bool v) : VVal(v) {}
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c39b0 value;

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
        value = VU_1422c39b0(v);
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

struct ThunkInfo_1422c39b0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c39b0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c39b0 {
    void (*fn)(void*, bool&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c39b0 DAT_1465818b0;

static inline Scaleform::GFx::AS3::Value GetDef1_1422c39b0() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2_1422c39b0() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_1422c39b0(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c39b0 {
    VM_1422c39b0* vm;
    Scaleform::GFx::AS3::Value* result;
    bool arg;

    UnboxArgV0_1422c39b0(VM_1422c39b0& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r), arg(false) {}
    ~UnboxArgV0_1422c39b0() {
        if (!vm->ExceptionThrown) {
            result->SetRet(arg);
        }
    }
};

struct UnboxArgV2_1422c39b0 : public UnboxArgV0_1422c39b0 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2_1422c39b0(VM_1422c39b0& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0_1422c39b0(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair_1422c39b0 {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair_1422c39b0(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c39b0
void FUN_1422c39b0(
    const void*,
    VM_1422c39b0& vm,
    const ThunkInfo_1422c39b0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair_1422c39b0 defs(PassRef_1422c39b0(GetDef1_1422c39b0()), PassRef_1422c39b0(GetDef2_1422c39b0()));
    UnboxArgV2_1422c39b0 args(vm, result, argc, argv, defs.d1, defs.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_1465818b0.adj;
        DAT_1465818b0.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace f4m_1422c39b0

// @f4 0x1422c3e10
namespace f4m_1422c3e10 {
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

struct Obj_1422c3e10 : public RefCountBaseGC<328> {};

struct VU_1422c3e10 {
    uint64_t raw;
    uint64_t hi;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c3e10 value;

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
extern "C" void FUN_142081560(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj_1422c3e10* obj);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_1422c3e10 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c3e10 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c3e10 {
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c3e10>&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c3e10 DAT_1465818d0;

static inline void AssignSPtr_1422c3e10(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c3e10> p) {
    FUN_142081560(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef1_1422c3e10() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2_1422c3e10() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_1422c3e10(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c3e10 {
    VM_1422c3e10* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c3e10> arg;

    UnboxArgV0_1422c3e10(VM_1422c3e10& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_1422c3e10() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr_1422c3e10(r, arg);
        }
    }
};

struct UnboxArgV2_1422c3e10 : public UnboxArgV0_1422c3e10 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2_1422c3e10(VM_1422c3e10& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0_1422c3e10(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair_1422c3e10 {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair_1422c3e10(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c3e10
void FUN_1422c3e10(
    const void*,
    VM_1422c3e10& vm,
    const ThunkInfo_1422c3e10& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair_1422c3e10 defs(PassRef_1422c3e10(GetDef1_1422c3e10()), PassRef_1422c3e10(GetDef2_1422c3e10()));
    UnboxArgV2_1422c3e10 args(vm, result, argc, argv, defs.d1, defs.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_1465818d0.adj;
        DAT_1465818d0.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace f4m_1422c3e10
