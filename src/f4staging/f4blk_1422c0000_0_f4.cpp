// src/f4staging/f4blk_1422c0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422c00e0
namespace f4m_1422c00e0 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;

    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

namespace AS3 {

class Value;
class Object;

namespace ClassTraits {
class Traits;
}

class Traits {
public:
    uint8_t unk00[0x80];
    class VM* pVM;
    uint8_t unk88[0x40];
    void* pInstTraits;
};

class VM {
public:
    enum ErrorID {
        eTypeCoercionFailedError = 0x40a,
        eWrongArgumentCountError = 0x458
    };
    class Error {
    public:
        uint64_t ID;
        ASStringNode* Message;
        Error(ErrorID id, VM& vm);
        ~Error() { Message->Release(); }
    };

    uint8_t unk00[0x200];
    ClassTraits::Traits* pElemTraits;

    Traits& GetValueTraits(const Value& v) const;
    void ThrowUninitializedError(const Error& e);
    void ThrowSecurityError(const Error& e);
};

class Value {
public:
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    bool IsUndefined() const { return (Flags & 0x1f) == 0; }
    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k - 12U) <= 3U || k == 10U) && ValLo == 0;
    }

    void Assign(const Value& v);
    void Assign(Object* v);
};

template <int Stat>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;
private:
    void ReleaseInternal() const;
public:
    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

class Object : public RefCountBaseGC<328> {
public:
    uint8_t unk24[0x04];
    Traits* pTraits;
};

class ArrayBase {
public:
    bool AppendCoerce(const Value& v, const ClassTraits::Traits& tr);
};

}  // namespace AS3
}  // namespace GFx

template <typename T>
class Pickable {
public:
    T* pV;
    Pickable() {}
    Pickable(T* p) : pV(p) {}
};

}  // namespace Scaleform

struct VecInst_1422c00e0 : public Scaleform::GFx::AS3::Object {
    uint8_t unk30[0x10];
    Scaleform::GFx::AS3::ArrayBase V;
};

struct VecSPtr_1422c00e0 {
    VecInst_1422c00e0* pObject;
    VecSPtr_1422c00e0(VecInst_1422c00e0* p) : pObject(p) {}
    ~VecSPtr_1422c00e0() {
        uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
        if ((raw & 1) == 0) {
            pObject->Release();
        }
    }
};

extern "C" Scaleform::Pickable<VecInst_1422c00e0>* FUN_1422caca0(Scaleform::Pickable<VecInst_1422c00e0>* out, void* instTraits);

struct VecClass_1422c00e0 {
    uint8_t unk00[0x28];
    Scaleform::GFx::AS3::Traits* pTraits;

    void Call(const Scaleform::GFx::AS3::Value& _this, Scaleform::GFx::AS3::Value& result, uint32_t argc, const Scaleform::GFx::AS3::Value* argv);
};

// src: PC_PDB_2019 0x1422c00e0
void VecClass_1422c00e0::Call(const Scaleform::GFx::AS3::Value&, Scaleform::GFx::AS3::Value& result, uint32_t argc, const Scaleform::GFx::AS3::Value* argv) {
    if (argc == 1) {
        const Scaleform::GFx::AS3::Value& arg = argv[0];
        if (arg.IsUndefined() || arg.IsNull()) {
            result.Assign(arg);
        } else {
            if (&pTraits->pVM->GetValueTraits(arg) == pTraits->pInstTraits) {
                result.Assign(arg);
            } else {
                Scaleform::Pickable<VecInst_1422c00e0> pk;
                VecSPtr_1422c00e0 v(FUN_1422caca0(&pk, pTraits->pInstTraits)->pV);
                Scaleform::GFx::AS3::VM* vm = v.pObject->pTraits->pVM;
                const Scaleform::GFx::AS3::ClassTraits::Traits& elemTr = *vm->pElemTraits;
                if (v.pObject->V.AppendCoerce(arg, elemTr)) {
                    result.Assign(v.pObject);
                } else {
                    Scaleform::GFx::AS3::VM* vm2 = pTraits->pVM;
                    vm2->ThrowUninitializedError(Scaleform::GFx::AS3::VM::Error(Scaleform::GFx::AS3::VM::eTypeCoercionFailedError, *vm2));
                }
            }
        }
    } else {
        Scaleform::GFx::AS3::VM* vm = pTraits->pVM;
        vm->ThrowSecurityError(Scaleform::GFx::AS3::VM::Error(Scaleform::GFx::AS3::VM::eWrongArgumentCountError, *vm));
    }
}
}   // namespace f4m_1422c00e0

// @f4 0x1422c0260
namespace f4m_1422c0260 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;

    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

namespace AS3 {

class Value;
class Object;

namespace ClassTraits {
class Traits;
}

class Traits {
public:
    uint8_t unk00[0x80];
    class VM* pVM;
    uint8_t unk88[0x40];
    void* pInstTraits;
    ClassTraits::Traits* pElemTraits;
};

class VM {
public:
    enum ErrorID {
        eTypeCoercionFailedError = 0x40a,
        eWrongArgumentCountError = 0x458
    };
    class Error {
    public:
        uint64_t ID;
        ASStringNode* Message;
        Error(ErrorID id, VM& vm);
        ~Error() { Message->Release(); }
    };

    Traits& GetValueTraits(const Value& v) const;
    void ThrowUninitializedError(const Error& e);
    void ThrowSecurityError(const Error& e);
};

class Value {
public:
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    bool IsUndefined() const { return (Flags & 0x1f) == 0; }
    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k - 12U) <= 3U || k == 10U) && ValLo == 0;
    }

    void Assign(const Value& v);
    void Assign(Object* v);
};

template <int Stat>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;
private:
    void ReleaseInternal() const;
public:
    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

class Object : public RefCountBaseGC<328> {
public:
    uint8_t unk24[0x04];
    Traits* pTraits;
};

class ArrayBase {
public:
    bool AppendCoerce(const Value& v, const ClassTraits::Traits& tr);
};

}  // namespace AS3
}  // namespace GFx

template <typename T>
class Pickable {
public:
    T* pV;
    Pickable() {}
    Pickable(T* p) : pV(p) {}
};

}  // namespace Scaleform

struct VecInst_1422c0260 : public Scaleform::GFx::AS3::Object {
    uint8_t unk30[0x10];
    Scaleform::GFx::AS3::ArrayBase V;
};

struct VecSPtr_1422c0260 {
    VecInst_1422c0260* pObject;
    VecSPtr_1422c0260(VecInst_1422c0260* p) : pObject(p) {}
    ~VecSPtr_1422c0260() {
        uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
        if ((raw & 1) == 0) {
            pObject->Release();
        }
    }
};

extern "C" {
Scaleform::Pickable<VecInst_1422c0260>* FUN_1422cad40(Scaleform::Pickable<VecInst_1422c0260>* out, void* instTraits);
Scaleform::GFx::AS3::Object* FUN_1420a3bb0(Scaleform::GFx::AS3::Traits* tr);
}

struct VecClass_1422c0260 {
    uint8_t unk00[0x28];
    Scaleform::GFx::AS3::Traits* pTraits;

    void Call(const Scaleform::GFx::AS3::Value& _this, Scaleform::GFx::AS3::Value& result, uint32_t argc, const Scaleform::GFx::AS3::Value* argv);
};

// src: PC_PDB_2019 0x1422c0260
void VecClass_1422c0260::Call(const Scaleform::GFx::AS3::Value&, Scaleform::GFx::AS3::Value& result, uint32_t argc, const Scaleform::GFx::AS3::Value* argv) {
    if (argc == 1) {
        const Scaleform::GFx::AS3::Value& arg = argv[0];
        if (arg.IsUndefined() || arg.IsNull()) {
            result.Assign(arg);
        } else {
            if (&pTraits->pVM->GetValueTraits(arg) == pTraits->pInstTraits) {
                result.Assign(arg);
            } else {
                Scaleform::Pickable<VecInst_1422c0260> pk;
                VecSPtr_1422c0260 v(FUN_1422cad40(&pk, pTraits->pInstTraits)->pV);
                const Scaleform::GFx::AS3::ClassTraits::Traits& elemTr = *FUN_1420a3bb0(v.pObject->pTraits)->pTraits->pElemTraits;
                if (v.pObject->V.AppendCoerce(arg, elemTr)) {
                    result.Assign(v.pObject);
                } else {
                    Scaleform::GFx::AS3::VM* vm2 = pTraits->pVM;
                    vm2->ThrowUninitializedError(Scaleform::GFx::AS3::VM::Error(Scaleform::GFx::AS3::VM::eTypeCoercionFailedError, *vm2));
                }
            }
        }
    } else {
        Scaleform::GFx::AS3::VM* vm = pTraits->pVM;
        vm->ThrowSecurityError(Scaleform::GFx::AS3::VM::Error(Scaleform::GFx::AS3::VM::eWrongArgumentCountError, *vm));
    }
}
}   // namespace f4m_1422c0260

// @f4 0x1422c03f0
namespace f4m_1422c03f0 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;

    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

namespace AS3 {

class Value;
class Object;

namespace ClassTraits {
class Traits;
}

class Traits {
public:
    uint8_t unk00[0x80];
    class VM* pVM;
    uint8_t unk88[0x40];
    void* pInstTraits;
};

class VM {
public:
    enum ErrorID {
        eTypeCoercionFailedError = 0x40a,
        eWrongArgumentCountError = 0x458
    };
    class Error {
    public:
        uint64_t ID;
        ASStringNode* Message;
        Error(ErrorID id, VM& vm);
        ~Error() { Message->Release(); }
    };

    uint8_t unk00[0x208];
    ClassTraits::Traits* pElemTraits;

    Traits& GetValueTraits(const Value& v) const;
    void ThrowUninitializedError(const Error& e);
    void ThrowSecurityError(const Error& e);
};

class Value {
public:
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    bool IsUndefined() const { return (Flags & 0x1f) == 0; }
    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k - 12U) <= 3U || k == 10U) && ValLo == 0;
    }

    void Assign(const Value& v);
    void Assign(Object* v);
};

template <int Stat>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;
private:
    void ReleaseInternal() const;
public:
    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

class Object : public RefCountBaseGC<328> {
public:
    uint8_t unk24[0x04];
    Traits* pTraits;
};

class ArrayBase {
public:
    bool AppendCoerce(const Value& v, const ClassTraits::Traits& tr);
};

}  // namespace AS3
}  // namespace GFx

template <typename T>
class Pickable {
public:
    T* pV;
    Pickable() {}
    Pickable(T* p) : pV(p) {}
};

}  // namespace Scaleform

struct VecInst_1422c03f0 : public Scaleform::GFx::AS3::Object {
    uint8_t unk30[0x10];
    Scaleform::GFx::AS3::ArrayBase V;
};

struct VecSPtr_1422c03f0 {
    VecInst_1422c03f0* pObject;
    VecSPtr_1422c03f0(VecInst_1422c03f0* p) : pObject(p) {}
    ~VecSPtr_1422c03f0() {
        uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
        if ((raw & 1) == 0) {
            pObject->Release();
        }
    }
};

extern "C" Scaleform::Pickable<VecInst_1422c03f0>* FUN_1422cade0(Scaleform::Pickable<VecInst_1422c03f0>* out, void* instTraits);

struct VecClass_1422c03f0 {
    uint8_t unk00[0x28];
    Scaleform::GFx::AS3::Traits* pTraits;

    void Call(const Scaleform::GFx::AS3::Value& _this, Scaleform::GFx::AS3::Value& result, uint32_t argc, const Scaleform::GFx::AS3::Value* argv);
};

// src: PC_PDB_2019 0x1422c03f0
void VecClass_1422c03f0::Call(const Scaleform::GFx::AS3::Value&, Scaleform::GFx::AS3::Value& result, uint32_t argc, const Scaleform::GFx::AS3::Value* argv) {
    if (argc == 1) {
        const Scaleform::GFx::AS3::Value& arg = argv[0];
        if (arg.IsUndefined() || arg.IsNull()) {
            result.Assign(arg);
        } else {
            if (&pTraits->pVM->GetValueTraits(arg) == pTraits->pInstTraits) {
                result.Assign(arg);
            } else {
                Scaleform::Pickable<VecInst_1422c03f0> pk;
                VecSPtr_1422c03f0 v(FUN_1422cade0(&pk, pTraits->pInstTraits)->pV);
                Scaleform::GFx::AS3::VM* vm = v.pObject->pTraits->pVM;
                const Scaleform::GFx::AS3::ClassTraits::Traits& elemTr = *vm->pElemTraits;
                if (v.pObject->V.AppendCoerce(arg, elemTr)) {
                    result.Assign(v.pObject);
                } else {
                    Scaleform::GFx::AS3::VM* vm2 = pTraits->pVM;
                    vm2->ThrowUninitializedError(Scaleform::GFx::AS3::VM::Error(Scaleform::GFx::AS3::VM::eTypeCoercionFailedError, *vm2));
                }
            }
        }
    } else {
        Scaleform::GFx::AS3::VM* vm = pTraits->pVM;
        vm->ThrowSecurityError(Scaleform::GFx::AS3::VM::Error(Scaleform::GFx::AS3::VM::eWrongArgumentCountError, *vm));
    }
}
}   // namespace f4m_1422c03f0

// @f4 0x1422c0570
namespace f4m_1422c0570 {
namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned int RefCount;
};

class ASString {
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

class Value {
public:
    enum KindType {
        kUndefined,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kThunkFunction,
        kString
    };
    enum {
        kKindMask = 0x1F
    };

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }

    unsigned long Flags;
    void* Bonus;
    void* value;
    void* value2;
};

class VM {
public:
    enum ErrorID {
        eCheckTypeFailedError = 1034
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);

        ErrorID ID;
        ASString Message;
    };

    void ThrowUninitializedError(const Error& e);
};

class CheckResult {
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
};

class ArrayBase {
public:
    virtual ~ArrayBase();

    VM& GetVM() const { return VMRef; }
    CheckResult CheckCallable(const Value& callback) const;

    bool Fixed;
    VM& VMRef;
};

// src: PC_PDB_2019 0x1422c0570
CheckResult ArrayBase::CheckCallable(const Value& callback) const {
    const Value::KindType kind = callback.GetKind();
    if (kind > Value::kNumber && static_cast<unsigned int>(kind - Value::kClassTraits) > 3) {
        return true;
    }
    VM& vm = GetVM();
    vm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, vm));
    return false;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422c0570

// @f4 0x1422c05e0
namespace f4m_1422c05e0 {
// src: PC_PDB_2019 0x1422c05e0
namespace Scaleform { namespace GFx {
class ASStringNode { public: char nodeState[0x18]; int refs; void ReleaseNode(); void Release() { if (--refs == 0) ReleaseNode(); } };
namespace AS3 {
class Value;
namespace ClassTraits {
class Traits { public:
    struct Methods { void* preceding[11]; bool (*Coerce)(const Traits*,const Value&,Value&); };
    Methods* methods;
};
}
class VM {
public:
    enum ErrorID { CheckTypeFailed = 1034 };
    class Error { public:
        ErrorID id;
        ASStringNode* message;
        Error(ErrorID,VM&);
        ~Error() { message->Release(); }
    };
    void ThrowUninitializedError(const Error&);
};
class CheckResult { bool result; public: CheckResult(bool value) : result(value) {} };
class ArrayBase {
    char arrayState[16];
    VM* vm;
public:
    CheckResult CheckCoerce(const ClassTraits::Traits&,const Value&,Value&) const;
};
CheckResult ArrayBase::CheckCoerce(const ClassTraits::Traits& traits,const Value& input,Value& coerced) const {
    if (!traits.methods->Coerce(&traits,input,coerced)) {
        VM& machine = *vm;
        machine.ThrowUninitializedError(VM::Error(VM::CheckTypeFailed,machine));
        return false;
    }
    return true;
}
} } }
}   // namespace f4m_1422c05e0

// @f4 0x1422c0720
namespace f4m_1422c0720 {
namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned int RefCount;
};

class ASString {
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

class Value {
public:
    unsigned long Flags;
    void* Bonus;
    void* value;
    void* value2;
};

namespace ClassTraits {
class Traits {
public:
    bool IsParentTypeOf(const Traits& other) const;
};
} // namespace ClassTraits

class VM {
public:
    enum ErrorID {
        eCheckTypeFailedError = 1034
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);

        ErrorID ID;
        ASString Message;
    };

    const ClassTraits::Traits& GetClassTraits(const Value& v) const;
    void ThrowUninitializedError(const Error& e);
};

class CheckResult {
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
};

class ArrayBase {
public:
    virtual ~ArrayBase();

    VM& GetVM() const { return VMRef; }
    CheckResult CheckCorrectType(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) const;

    bool Fixed;
    VM& VMRef;
};

// src: PC_PDB_2019 0x1422c0720
CheckResult ArrayBase::CheckCorrectType(unsigned int argc, const Value* const argv,
                                        const ClassTraits::Traits& tr) const {
    unsigned int i = 0;
    if (argc != 0) {
        for (; i < argc; ++i) {
            if (!tr.IsParentTypeOf(GetVM().GetClassTraits(argv[i]))) {
                VM& vm = GetVM();
                vm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, vm));
                return false;
            }
        }
        return true;
    }
    return true;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422c0720

// @f4 0x1422c07e0
namespace f4m_1422c07e0 {
// src: PC_PDB_2019 0x1422c07e0
namespace Scaleform {
namespace GFx {

class ASStringNode
{
public:
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char*   pData;
    void*         pManager;
    ASStringNode* pNextAlloc;
    unsigned      RefCount;
};

class ASString
{
public:
    ~ASString()
    {
        pNode->Release();
    }

    ASStringNode* pNode;
};

namespace AS3 {

class VM
{
public:
    enum ErrorID { eVectorFixedError = 1126 };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

        int      ID;
        ASString Message;
    };

    void ThrowSecurityError(const Error& error);
};

class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
};

class ArrayBase
{
public:
    virtual ~ArrayBase();

    CheckResult CheckFixed() const;

    bool Fixed;
    VM&  VMRef;
};

CheckResult ArrayBase::CheckFixed() const
{
    if (Fixed)
    {
        VM& vm = VMRef;
        vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
    }
    return !Fixed;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422c07e0

// @f4 0x1422c0a70
namespace f4m_1422c0a70 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
class Value;

namespace Impl {
    // src: PC_PDB_2019 0x1422c0a70
    int CompareFunct(VM& vm, const Value& Funct, const Value& a, const Value& b);
}

class CheckResult {
    bool ok;
public:
    CheckResult(bool b = false) : ok(b) {}
    operator bool() const { return ok; }
};

extern "C" void FUN_1420c6890(void* val);
extern "C" bool FUN_1421ae800(double v);
extern "C" bool FUN_1421ae820(double v);

class Value {
    friend int Impl::CompareFunct(VM& vm, const Value& Funct, const Value& a, const Value& b);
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
        uint64_t v[2];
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

    CheckResult Convert2Number(double& v) const;
    static const Value& GetUndefined();
};

class VM {
    friend int Impl::CompareFunct(VM& vm, const Value& Funct, const Value& a, const Value& b);
    void ExecuteInternalUnsafe(const Value& funct, const Value& target, Value& result, unsigned int argc, const Value* argv, bool isNew);

public:
    char pad_00[0xa8];
    bool HandleException;
};

namespace NumberUtil {
    inline bool IsNEGATIVE_INFINITY(double v)
    {
        return *(const uint64_t*)&v == 0xfff0000000000000ULL;
    }
    inline bool IsPOSITIVE_INFINITY(double v)
    {
        return *(const uint64_t*)&v == 0x7ff0000000000000ULL;
    }
}

namespace Impl {

// src: PC_PDB_2019 0x1422c0a70
int CompareFunct(VM& vm, const Value& Funct, const Value& a, const Value& b)
{
    Value result;
    Value argv[2] = { a, b };
    const Value& target = Value::GetUndefined();
    vm.ExecuteInternalUnsafe(Funct, target, result, 2, argv, false);
    if (!vm.HandleException)
    {
        double n;
        if (result.Convert2Number(n))
        {
            if (NumberUtil::IsNEGATIVE_INFINITY(n))
                return -1;
            if (NumberUtil::IsPOSITIVE_INFINITY(n))
                return 1;
            if (FUN_1421ae800(n))
                return -1;
            if (FUN_1421ae820(n))
                return 1;
            if (n != 0.0)
                return n < 0.0 ? -1 : 1;
        }
    }
    return 0;
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422c0a70
