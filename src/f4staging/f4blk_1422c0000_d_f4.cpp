// src/f4staging/f4blk_1422c0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1422cd8b0
namespace f4m_1422cd8b0 {
// src: PC_PDB_2019 0x1422cd8b0 (Scaleform/GFx/AS3/Obj/Vec/AS3_Obj_Vec_All.cpp)

namespace Scaleform {

typedef unsigned __int64 UPInt;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorDH {
};

// src: Scaleform SDK (ArrayDataDH)
template <class T, class Allocator, class SizePolicy>
class ArrayDataDH {
public:
    void Resize(UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
    const void* pHeap;
};

// src: Scaleform SDK (ArrayDH)
template <class T, int SID, class SizePolicy>
class ArrayDH {
public:
    typedef ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> BaseType;

    UPInt GetSize() const { return Data.Size; }
    void Resize(UPInt newSize) { Data.Resize(newSize); }
    T& operator[](UPInt index) { return Data.Data[index]; }

    BaseType Data;
};

namespace GFx {

struct ASStringNode {
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount;
};

class ASString {
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

class VM {
public:
    enum ErrorID {
        eVectorFixedError = 1126
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);

        int ID;
        ASString Message;
    };

    void ThrowSecurityError(const Error& e);   // 0x1420d87c0, the name the shared symbols give this address
};

// src: PC_PDB_2019 (Scaleform::GFx::AS3::CheckResult)
class CheckResult {
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
};

// src: Scaleform SDK (AS3 ArrayBase)
class ArrayBase {
public:
    VM& GetVM() const { return *pVM; }

    bool CheckFixed() const
    {
        if (Fixed)
            GetVM().ThrowSecurityError(VM::Error(VM::eVectorFixedError, GetVM()));
        return !Fixed;
    }

    void* vtable;   // 00
    bool Fixed;     // 08
    VM* pVM;        // 10
};

// src: Scaleform SDK (AS3 VectorBase<T>)
template <class T>
class VectorBase : public ArrayBase {
public:
    CheckResult Resize(UPInt newSise)
    {
        if (CheckFixed()) {
            UPInt i = ValueA.GetSize();
            ValueA.Resize(newSise);
            for (; i < newSise; ++i)
                ValueA[i] = T();
            return true;
        }
        return false;
    }

    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;   // 18
};

template CheckResult VectorBase<long>::Resize(UPInt newSise);

}
}
}
}   // namespace f4m_1422cd8b0

// @f4 0x1422cda60
namespace f4m_1422cda60 {
// src: PDB 1.10.155

namespace Scaleform {
template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline Ptr() : pObject(0) {}
    __forceinline Ptr(T* p) : pObject(p) {
        if (pObject) {
            ++pObject->RefCount;
        }
    }
    __forceinline Ptr<T>& operator=(const Ptr<T>& o) {
        if (o.pObject) {
            ++o.pObject->RefCount;
        }
        T* old = pObject;
        if (old) {
            if (--old->RefCount == 0) {
                old->ReleaseNode();
            }
        }
        pObject = o.pObject;
        return *this;
    }
    __forceinline ~Ptr() {
        T* old = pObject;
        if (old) {
            if (--old->RefCount == 0) {
                old->ReleaseNode();
            }
        }
    }
};
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void Resize(size_t newSize) {
        size_t oldSize = this->Size;
        this->ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize) {
            T* p = this->Data + oldSize;
            size_t cnt = newSize - oldSize;
            for (; cnt; --cnt, ++p) {
                ::new (p) T();
            }
        }
    }
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
struct StringManagerBuiltins {
    uint8_t unk00[0x68];
    ASStringNode NullNode;
};
struct StringManager {
    uint8_t unk00[0x208];
    StringManagerBuiltins* pBuiltins;
};
namespace AS3 {
class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};
class VM {
public:
    uint8_t unk00[0x10];
    StringManager* pStringManager;
    enum ErrorID { eVectorFixedError = 0x466 };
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
    CheckResult Resize_1422cda60(size_t newSize);
};
}
}
}

template <>
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>>::Resize_1422cda60(size_t newSize) {
    if (CheckFixed()) {
        size_t oldSize = V.Size;
        V.Resize(newSize);
        for (size_t i = oldSize; i < newSize; ++i) {
            V.Data[i] = Ptr<GFx::ASStringNode>(&pVM->pStringManager->pBuiltins->NullNode);
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1422cda60

// @f4 0x1422cdbb0
namespace f4m_1422cdbb0 {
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
template <class ArrayData>
struct ArrayBase {
    ArrayData Data;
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
    void AddRefWeakRef() const;
    void ReleaseWeakRef();
public:
    uint32_t Flags;
    uint32_t unk04;
    void* Bonus;
    uint64_t V1;
    uint64_t V2;

    static const Value& GetNull();
    void AddRefInternal() const;
    void Assign(const Value& other);
    __forceinline int GetKind() const { return static_cast<int>(Flags & 0x1f); }
    __forceinline bool IsWeakRef() const { return ((Flags & (1u << 9)) >> 9) != 0; }
    __forceinline Value(const Value& other)
        : Flags(other.Flags)
        , Bonus(other.Bonus)
        , V1(other.V1)
        , V2(other.V2)
    {
        if (other.GetKind() > 9) {
            if (other.IsWeakRef()) {
                other.AddRefWeakRef();
            } else {
                other.AddRefInternal();
            }
        }
    }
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
class VM {
public:
    enum ErrorID { eVectorFixedError = 0x466 };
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
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayBase<ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy>> V;

    __forceinline bool CheckFixed() const {
        if (Fixed) {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }
    CheckResult Resize_1422cdbb0(size_t newSize);
};
}
}
}

template <>
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::Resize_1422cdbb0(size_t newSize) {
    if (CheckFixed()) {
        size_t oldSize = V.Data.Size;
        V.Resize(newSize);
        for (size_t i = oldSize; i < newSize; ++i) {
            V.Data.Data[i].Assign(Value(Value::GetNull()));
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1422cdbb0
