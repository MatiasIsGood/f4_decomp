// src/f4staging/f4blk_1422c0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1422cc110
namespace f4m_1422cc110 {
// src: PDB 1.10.155

namespace Scaleform {
template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline Ptr(const Ptr<T>& o) {
        if (o.pObject) {
            ++o.pObject->RefCount;
        }
        pObject = o.pObject;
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
    __forceinline void PushBack(const T& val) {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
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
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    __forceinline bool CheckFixed() const {
        if (Fixed) {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }
    void PushBack_1422cc110(const T& v);
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>>::PushBack_1422cc110(
    const Scaleform::Ptr<Scaleform::GFx::ASStringNode>& v)
{
    if (!CheckFixed()) {
        return;
    }
    V.PushBack(v);
}
}   // namespace f4m_1422cc110

// @f4 0x1422cc1b0
namespace f4m_1422cc1b0 {
// src: PDB 1.10.155

extern "C" void FUN_1420c6890(void*);

namespace Scaleform {
template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline Ptr(T* p) : pObject(p) {
        if (pObject) {
            ++pObject->RefCount;
        }
    }
    __forceinline Ptr(const Ptr<T>& o) {
        if (o.pObject) {
            ++o.pObject->RefCount;
        }
        pObject = o.pObject;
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
    __forceinline void PushBack(const T& val) {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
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
    void PushBack_1422cc1b0(unsigned argc, const Value* argv, const ClassTraits::Traits& tr);
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>>::PushBack_1422cc1b0(
    unsigned argc, const Value* argv, const ClassTraits::Traits& tr)
{
    if (!CheckFixed()) {
        return;
    }
    for (unsigned i = 0; i < argc; ++i) {
        Value val;
        if (!tr.CoerceValue(argv[i], val)) {
            VM& vm = *pVM;
            vm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, vm));
            return;
        }
        V.PushBack(Ptr<GFx::ASStringNode>(val.VStr));
    }
}
}   // namespace f4m_1422cc1b0

// @f4 0x1422cc3d0
namespace f4m_1422cc3d0 {
// src: PDB 1.10.155

extern "C" void FUN_1420c6890(void*);

namespace Scaleform {
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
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

    __forceinline bool CheckFixed() const {
        if (Fixed) {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }
protected:
    void PushBackUnsafe(const Value& v);
public:
    void PushBack_1422cc3d0(unsigned argc, const Value* argv, const ClassTraits::Traits& tr);
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::PushBack_1422cc3d0(
    unsigned argc, const Value* argv, const ClassTraits::Traits& tr)
{
    if (!CheckFixed()) {
        return;
    }
    for (unsigned i = 0; i < argc; ++i) {
        Value val;
        if (!tr.CoerceValue(argv[i], val)) {
            VM& vm = *pVM;
            vm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, vm));
            return;
        }
        PushBackUnsafe(val);
    }
}
}   // namespace f4m_1422cc3d0

// @f4 0x1422cc5f0
namespace f4m_1422cc5f0 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

template <class T, int Stat>
struct AllocatorDH {};

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    T* Data;
    UPInt Size;
    SizePolicy Policy;
    void Reserve(const void* pheapAddr, UPInt newCapacity);
};

template <class T, int N, class SizePolicy>
struct ArrayDH : ArrayDataBase<T, AllocatorDH<T, N>, SizePolicy> {
    void* pHeap;

    void PushBack(const T& val)
    {
        void* pheap = pHeap;
        UPInt oldSize = this->Size;
        UPInt newSize = oldSize + 1;
        if (newSize < oldSize)
        {
            if (newSize < (this->Policy.Capacity >> 1))
                this->Reserve(pheap, newSize);
        }
        else if (newSize > this->Policy.Capacity)
        {
            this->Reserve(pheap, newSize + (newSize >> 2));
        }
        this->Size = newSize;
        T* p = this->Data + newSize - 1;
        if (p)
            *p = val;
    }
};

namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode() throw();
    char pad[0x18];
    unsigned int RefCount;   // 0x18
};

class ASString
{
public:
    ~ASString() throw()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }
    ASStringNode* pNode;
};

namespace AS3 {

class VM
{
public:
    enum ErrorID { eVectorFixedError = 0x466 };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        ErrorID ID;
        ASString Message;       // 0x08
    };

    void ThrowSecurityError(const Error& err);
};

template <class T>
class VectorBase
{
public:
    bool CheckFixed()
    {
        if (Fixed)
        {
            VM& vm = VMRef;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return Fixed;
    }

    void* vptr;
    bool Fixed;             // 0x08
    VM& VMRef;              // 0x10
    ArrayDH<T, 2, ArrayDefaultPolicy> Data;     // 0x18
};

namespace Instances {

namespace fl {
class Object
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    char pad[0x40 - 8];
};
}

namespace fl_vec {

class Vector_uint : public fl::Object
{
public:
    void PushBack(unsigned long v);

    VectorBase<unsigned long> V;    // 0x40
};

// src: PC_PDB_2019 0x1422cc5f0
void Vector_uint::PushBack(unsigned long v)
{
    if (!V.CheckFixed())
        V.Data.PushBack(v);
}

}}}}}
}   // namespace f4m_1422cc5f0

// @f4 0x1422cc8a0
namespace f4m_1422cc8a0 {
namespace Scaleform {

typedef unsigned __int64 UPInt;
struct ArrayDefaultPolicy { UPInt Capacity; };
class MemoryHeap;

template<class T, int Stat> struct AllocatorDH {};

template<class T, class Allocator, class Policy>
class ArrayDataBase
{
public:
    void ResizeNoConstruct(const void* heap, UPInt size);
    T* Data;
    UPInt Size;
    Policy SizePolicy;
};

template<class T, int Stat, class Policy>
class ArrayDH : public ArrayDataBase<T, AllocatorDH<T, Stat>, Policy>
{
public:
    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        new (this->Data + (this->Size - 1)) T(val);
    }
    MemoryHeap* pHeap;
};

namespace GFx { namespace AS3 {

class Value;
void FUN_1420c6890(Value* apValue);

class Value
{
public:
    Value(const Value& src) : Flags(src.Flags), Bonus(src.Bonus), value(src.value)
    {
        if (src.IsRefCounted())
        {
            if (src.IsWeakRef())
                src.AddRefWeakRef();
            else
                src.AddRefInternal();
        }
    }
    ~Value()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }

    enum KindType { kLastValueKind = 9 };  // kinds above this one hold a reference

    KindType GetKind() const { return (KindType)(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    bool IsRefCounted() const { return GetKind() > kLastValueKind; }

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void ReleaseWeakRef();

    unsigned long Flags;
    struct Extra { void* pFirst; } Bonus;
    struct VU { void* First; void* Second; } value;
};

class ArrayBase
{
public:
    virtual ~ArrayBase();
    void* uiUnknown08;  // meaning unknown
    void* uiUnknown10;  // meaning unknown
};

template<class T>
class VectorBase : public ArrayBase
{
protected:
    void PushBackUnsafe(const T& v);
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;
};

// src: PC_PDB_2019 0x1422cc8a0
template<class T>
void VectorBase<T>::PushBackUnsafe(const T& v)
{
    T tmp(v);
    ValueA.PushBack(tmp);
}

template class VectorBase<Value>;

}}}
}   // namespace f4m_1422cc8a0
