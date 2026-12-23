// src/f4staging/f4blk_1422c0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422ce370
namespace f4m_1422ce370 {
// src: PDB 1.10.155

extern "C" void FUN_1420c6890(void*);

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    void Resize(size_t newSize);
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};
class Value {
private:
    void ReleaseWeakRef();
public:
    uint32_t Flags;
    uint32_t unk04;
    void* Bonus;
    long VInt;
    uint8_t unk14[0x0c];

    __forceinline Value() : Flags(0), Bonus(0) {}
    __forceinline int GetKind() const { return static_cast<int>(Flags & 0x1f); }
    __forceinline bool IsWeakRef() const { return ((Flags & (1u << 9)) >> 9) != 0; }
    __forceinline ~Value() {
        if (GetKind() > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                FUN_1420c6890(this);
            }
        }
    }
};
namespace ClassTraits {
class Traits {
public:
    virtual void pad0();
    virtual void pad1();
    virtual void pad2();
    virtual void pad3();
    virtual void pad4();
    virtual void pad5();
    virtual void pad6();
    virtual void pad7();
    virtual void pad8();
    virtual void pad9();
    virtual void pad10();
    virtual bool CoerceValue(const Value& value, Value& result) const;
};
}
class VM {
public:
    enum ErrorID {
        eCheckTypeFailedError = 0x40a,
        eVectorRangeError = 0x465,
        eVectorFixedError = 0x466
    };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
    void ThrowUninitializedError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    __forceinline bool CheckFixed() const {
        if (Fixed) {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }
    __forceinline CheckResult ResizeInline(size_t newSize) {
        if (CheckFixed()) {
            size_t oldSize = V.Size;
            V.Resize(newSize);
            for (size_t i = oldSize; i < newSize; ++i) {
                V.Data[i] = 0;
            }
            return true;
        }
        return false;
    }
    CheckResult Set_1422ce370(uint32_t ind, const Value& v, const ClassTraits::Traits& tr);
};
}
}
}

template <>
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VectorBase<long>::Set_1422ce370(
    uint32_t ind, const Value& v, const ClassTraits::Traits& tr)
{
    if (Fixed && ind >= static_cast<uint32_t>(V.Size)) {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eVectorRangeError, vm));
        return false;
    }
    if (ind > static_cast<uint32_t>(V.Size)) {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eVectorRangeError, vm));
        return false;
    }
    if (ind == static_cast<uint32_t>(V.Size)) {
        if (!ResizeInline(ind + 1)) {
            return false;
        }
    }
    Value coerced;
    if (!tr.CoerceValue(v, coerced)) {
        VM& vm = *pVM;
        vm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, vm));
        return false;
    }
    V.Data[ind] = coerced.VInt;
    return true;
}
}   // namespace f4m_1422ce370

// @f4 0x1422ce530
namespace f4m_1422ce530 {
// src: PDB 1.10.155

extern "C" void FUN_1420c6890(void*);

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};
class Value {
private:
    void ReleaseWeakRef();
public:
    uint32_t Flags;
    uint32_t unk04;
    void* Bonus;
    double VNumber;
    uint64_t unk18;

    __forceinline Value() : Flags(0), Bonus(0) {}
    __forceinline int GetKind() const { return static_cast<int>(Flags & 0x1f); }
    __forceinline bool IsWeakRef() const { return ((Flags & (1u << 9)) >> 9) != 0; }
    __forceinline ~Value() {
        if (GetKind() > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                FUN_1420c6890(this);
            }
        }
    }
};
namespace ClassTraits {
class Traits {
public:
    virtual void pad0();
    virtual void pad1();
    virtual void pad2();
    virtual void pad3();
    virtual void pad4();
    virtual void pad5();
    virtual void pad6();
    virtual void pad7();
    virtual void pad8();
    virtual void pad9();
    virtual void pad10();
    virtual bool CoerceValue(const Value& value, Value& result) const;
};
}
class VM {
public:
    enum ErrorID {
        eCheckTypeFailedError = 0x40a,
        eVectorRangeError = 0x465
    };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
    void ThrowUninitializedError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    CheckResult Resize(size_t newSize);
    CheckResult Set_1422ce530(uint32_t ind, const Value& v, const ClassTraits::Traits& tr);
};
}
}
}

template <>
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VectorBase<double>::Set_1422ce530(
    uint32_t ind, const Value& v, const ClassTraits::Traits& tr)
{
    if (Fixed && ind >= static_cast<uint32_t>(V.Size)) {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eVectorRangeError, vm));
        return false;
    }
    if (ind > static_cast<uint32_t>(V.Size)) {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eVectorRangeError, vm));
        return false;
    }
    if (ind == static_cast<uint32_t>(V.Size)) {
        if (!Resize(ind + 1)) {
            return false;
        }
    }
    Value coerced;
    if (!tr.CoerceValue(v, coerced)) {
        VM& vm = *pVM;
        vm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, vm));
        return false;
    }
    V.Data[ind] = coerced.VNumber;
    return true;
}
}   // namespace f4m_1422ce530

// @f4 0x1422ce660
namespace f4m_1422ce660 {
// src: PDB 1.10.155

extern "C" void FUN_1420c6890(void*);

namespace Scaleform {
template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline Ptr<T>& operator=(T* p) {
        if (p) {
            ++p->RefCount;
        }
        T* old = pObject;
        if (old) {
            if (--old->RefCount == 0) {
                old->ReleaseNode();
            }
        }
        pObject = p;
        return *this;
    }
};
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};
class Value {
private:
    void ReleaseWeakRef();
public:
    uint32_t Flags;
    uint32_t unk04;
    void* Bonus;
    ASStringNode* VStr;
    uint64_t unk18;

    __forceinline Value() : Flags(0), Bonus(0) {}
    __forceinline int GetKind() const { return static_cast<int>(Flags & 0x1f); }
    __forceinline bool IsWeakRef() const { return ((Flags & (1u << 9)) >> 9) != 0; }
    __forceinline ~Value() {
        if (GetKind() > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                FUN_1420c6890(this);
            }
        }
    }
};
namespace ClassTraits {
class Traits {
public:
    virtual void pad0();
    virtual void pad1();
    virtual void pad2();
    virtual void pad3();
    virtual void pad4();
    virtual void pad5();
    virtual void pad6();
    virtual void pad7();
    virtual void pad8();
    virtual void pad9();
    virtual void pad10();
    virtual bool CoerceValue(const Value& value, Value& result) const;
};
}
class VM {
public:
    enum ErrorID {
        eCheckTypeFailedError = 0x40a,
        eVectorRangeError = 0x465
    };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
    void ThrowUninitializedError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    CheckResult Resize(size_t newSize);
    CheckResult Set_1422ce660(uint32_t ind, const Value& v, const ClassTraits::Traits& tr);
};
}
}
}

template <>
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>>::Set_1422ce660(
    uint32_t ind, const Value& v, const ClassTraits::Traits& tr)
{
    if (Fixed && ind >= static_cast<uint32_t>(V.Size)) {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eVectorRangeError, vm));
        return false;
    }
    if (ind > static_cast<uint32_t>(V.Size)) {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eVectorRangeError, vm));
        return false;
    }
    if (ind == static_cast<uint32_t>(V.Size)) {
        if (!Resize(ind + 1)) {
            return false;
        }
    }
    Value coerced;
    if (!tr.CoerceValue(v, coerced)) {
        VM& vm = *pVM;
        vm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, vm));
        return false;
    }
    V.Data[ind] = coerced.VStr;
    return true;
}
}   // namespace f4m_1422ce660

// @f4 0x1422ce7b0
namespace f4m_1422ce7b0 {
// src: PDB 1.10.155

extern "C" void FUN_1420c6890(void*);

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};
class Value {
private:
    void ReleaseWeakRef();
public:
    uint32_t Flags;
    uint32_t unk04;
    void* Bonus;
    uint64_t V1;
    uint64_t V2;

    __forceinline Value() : Flags(0), Bonus(0) {}
    __forceinline int GetKind() const { return static_cast<int>(Flags & 0x1f); }
    __forceinline bool IsWeakRef() const { return ((Flags & (1u << 9)) >> 9) != 0; }
    __forceinline ~Value() {
        if (GetKind() > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                FUN_1420c6890(this);
            }
        }
    }
};
namespace ClassTraits {
class Traits {
public:
    virtual void pad0();
    virtual void pad1();
    virtual void pad2();
    virtual void pad3();
    virtual void pad4();
    virtual void pad5();
    virtual void pad6();
    virtual void pad7();
    virtual void pad8();
    virtual void pad9();
    virtual void pad10();
    virtual bool CoerceValue(const Value& value, Value& result) const;
};
}
class VM {
public:
    enum ErrorID {
        eCheckTypeFailedError = 0x40a,
        eVectorRangeError = 0x465
    };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
    void ThrowUninitializedError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    CheckResult Resize(size_t newSize);
    void SetUnsafe(unsigned long ind, const Value& v);
    CheckResult Set_1422ce7b0(unsigned long ind, const Value& v, const ClassTraits::Traits& tr);
};
}
}
}

template <>
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::Set_1422ce7b0(
    unsigned long ind, const Value& v, const ClassTraits::Traits& tr)
{
    if (Fixed && ind >= static_cast<unsigned long>(V.Size)) {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eVectorRangeError, vm));
        return false;
    }
    if (ind > static_cast<unsigned long>(V.Size)) {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eVectorRangeError, vm));
        return false;
    }
    if (ind == static_cast<unsigned long>(V.Size)) {
        if (!Resize(ind + 1)) {
            return false;
        }
    }
    Value coerced;
    if (!tr.CoerceValue(v, coerced)) {
        VM& vm = *pVM;
        vm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, vm));
        return false;
    }
    SetUnsafe(ind, coerced);
    return true;
}
}   // namespace f4m_1422ce7b0

// @f4 0x1422cee10
namespace f4m_1422cee10 {
void FUN_1420c6890(void* value);

namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    Value(const Value& src)
        : Flags(src.Flags), v1(src.v1), v2(src.v2), v3(src.v3)
    {
        src.AddRef();
    }
    ~Value()
    {
        if ((int)(Flags & 0x1f) > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }
    void Assign(const Value& other);

    bool IsWeakRef() const { return (Flags >> 9) & 1; }

    uint32_t Flags;     // 0x00
    uint32_t pad04;
    uint64_t v1;        // 0x08
    uint64_t v2;        // 0x10
    uint64_t v3;        // 0x18

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void ReleaseWeakRef();
    void AddRef() const
    {
        if ((int)(Flags & 0x1f) > 9)
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }
};

class ArrayBase
{
public:
    char pad00[0x18];
};

template <class T>
class VectorBase : public ArrayBase
{
public:
    // src: PC_PDB_2019 0x1422cee10
    void SetUnsafe(unsigned long ind, const Value& v);

    Value* ValueAData;          // 0x18
    uint64_t ValueASize;        // 0x20
    uint64_t ValueACapacity;    // 0x28
};

template <>
void VectorBase<Value>::SetUnsafe(unsigned long ind, const Value& v)
{
    Value tmp(v);
    ValueAData[ind].Assign(tmp);
}

}}}
}   // namespace f4m_1422cee10
