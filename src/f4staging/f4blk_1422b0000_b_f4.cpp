// src/f4staging/f4blk_1422b0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1422bb6b0
namespace f4m_1422bb6b0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;

class Value
{
public:
    enum { kInt = 2 };

    Value(long v) throw() : Flags(kInt), Bonus(0), VInt(v) {}

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    long VInt;
    void* pad18;

    void FUN_1420c6890() throw();      // Release
    bool IsWeakRef() const throw() { return (Flags >> 9) & 1; }

    ~Value() throw()
    {
        if ((int)(Flags & 0x1f) > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890();
        }
    }

private:
    void ReleaseWeakRef() throw();
};

namespace Impl {
int CompareFunct(VM& vm, const Value& func, const Value& a, const Value& b);
}

template <class T>
class VectorBase
{
public:
    class CompareValuePtr
    {
    public:
        bool operator()(const T* a, const T* b) const;

        VM& Vm;
        const Value& Func;
    };
};

// src: PC_PDB_2019 0x1422bb6b0
template <>
bool VectorBase<long>::CompareValuePtr::operator()(const long* a, const long* b) const
{
    Value vb(*b);
    Value va(*a);
    return Impl::CompareFunct(Vm, Func, va, vb) < 0;
}

}
}
}
}   // namespace f4m_1422bb6b0

// @f4 0x1422bb8c0
namespace f4m_1422bb8c0 {
// src: PDB 1.10.155

extern "C" void FUN_1420c6890(void*);

namespace Scaleform {
template <class T>
class Ptr {
public:
    T* pObject;
};
namespace GFx {
struct ASStringNode;
namespace AS3 {
class VM;
class Value {
private:
    void ReleaseWeakRef();
public:
    uint32_t Flags;
    uint32_t unk04;
    void* Bonus;
    uint64_t V1;
    uint64_t V2;

    Value(ASStringNode* p);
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
namespace Impl {
int CompareFunct(VM& vm, const Value& funct, const Value& a, const Value& b);
}
template <class T>
class VectorBase {
public:
    class CompareValuePtr {
    public:
        VM* pVM;
        const Value* Func;
        bool Call_1422bb8c0(const T* a, const T* b) const;
    };
};
}
}
}

template <>
bool Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>>::CompareValuePtr::Call_1422bb8c0(
    const Scaleform::Ptr<Scaleform::GFx::ASStringNode>* a,
    const Scaleform::Ptr<Scaleform::GFx::ASStringNode>* b) const
{
    GFx::ASStringNode* pa = a->pObject;
    VM& vm = *pVM;
    return Impl::CompareFunct(vm, *Func, Value(pa), Value(b->pObject)) < 0;
}
}   // namespace f4m_1422bb8c0

// @f4 0x1422bbb50
namespace f4m_1422bbb50 {
// src: PDB 1.10.155

extern "C" void FUN_1420c6890(void*);

namespace Scaleform {
template <class T>
class Ptr {
public:
    T* pObject;
};
template <class T1, class T2>
struct Pair {
    T1 First;
    T2 Second;
    __forceinline Pair(const T1& f, const T2& s) : First(f), Second(s) {}
};
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void Reserve(const void* pheapAddr, size_t newCapacity);
    __forceinline void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < PolicyCapacity / 2) {
                Reserve(pheapAddr, newSize);
            }
        } else if (newSize > PolicyCapacity) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void ResizeNoConstruct(size_t newSize) {
        ArrayDataBase<T, Alloc, Policy>::ResizeNoConstruct(pHeap, newSize);
    }
    __forceinline void PushBack(const T& val) {
        ResizeNoConstruct(this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};
template <class T>
struct ArrayDH {
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> Data;
    __forceinline void PushBack(const T& val) { Data.PushBack(val); }
};
namespace GFx {
struct ASStringNode;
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
    __forceinline int GetKind() const { return static_cast<int>(Flags & 0x1f); }
    __forceinline bool IsWeakRef() const { return ((Flags & (1u << 9)) >> 9) != 0; }

    uint32_t unk04;
    void* Bonus;
    uint64_t V1;
    uint64_t V2;

    Value(ASStringNode* p);
    __forceinline ~Value() {
        if (GetKind() > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                FUN_1420c6890(this);
            }
        }
    }
    CheckResult Convert2Number(double& result) const;
};
template <class T>
class VectorBase {
public:
    class Value2NumberCollector {
    public:
        void* vftable;
        ArrayDH<Pair<double, unsigned long>>* Pairs;
        void Call_1422bbb50(unsigned long ind, const T& v);
    };
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>>::Value2NumberCollector::Call_1422bbb50(
    unsigned long ind, const Scaleform::Ptr<Scaleform::GFx::ASStringNode>& v)
{
    double num;
    Value val(v.pObject);
    if (val.Convert2Number(num)) {
        Pairs->PushBack(Pair<double, unsigned long>(num, ind));
    }
}
}   // namespace f4m_1422bbb50

// @f4 0x1422bbcf0
namespace f4m_1422bbcf0 {
// src: PDB 1.10.155

extern "C" void FUN_1420c6890(void*);

namespace Scaleform {
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
class ASString {
public:
    ASStringNode* pNode;
    __forceinline ASString(ASStringNode* p) : pNode(p) {
        ++pNode->RefCount;
    }
    __forceinline ASString(const ASString& o) : pNode(o.pNode) {
        ++pNode->RefCount;
    }
    __forceinline ~ASString() {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0) {
            p->ReleaseNode();
        }
    }
};
struct StringManagerBuiltins {
    uint8_t unk00[0x40];
    ASStringNode EmptyNode;
};
struct StringManager {
    uint8_t unk00[0x208];
    StringManagerBuiltins* pBuiltins;
};
}
template <class T1, class T2>
struct Pair {
    T1 First;
    T2 Second;
    __forceinline Pair(const T1& f, const T2& s) : First(f), Second(s) {}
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
template <class T>
struct ArrayDH {
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> Data;
    __forceinline void PushBack(const T& val) { Data.PushBack(val); }
};
namespace GFx {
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
    __forceinline int GetKind() const { return static_cast<int>(Flags & 0x1f); }
    __forceinline bool IsWeakRef() const { return ((Flags & (1u << 9)) >> 9) != 0; }

    uint32_t unk04;
    void* Bonus;
    long Val;
    uint8_t unk14[0x0c];

    __forceinline Value(long v) : Flags(2), Bonus(0), Val(v) {}
    __forceinline ~Value() {
        if (GetKind() > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                FUN_1420c6890(this);
            }
        }
    }
    CheckResult Convert2String(ASString& result) const;
};
class VM {
public:
    uint8_t unk00[0x10];
    StringManager* pStringManager;
    __forceinline ASString CreateEmptyString() const {
        return ASString(&pStringManager->pBuiltins->EmptyNode);
    }
};
template <class T>
class VectorBase {
public:
    class Value2StrCollector {
    public:
        void* vftable;
        VM* pVM;
        ArrayDH<Pair<ASString, unsigned long>>* Pairs;
        void Call_1422bbcf0(unsigned long ind, const T& v);
    };
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<long>::Value2StrCollector::Call_1422bbcf0(
    unsigned long ind, const long& v)
{
    GFx::ASString str(pVM->CreateEmptyString());
    if (!Value(v).Convert2String(str)) {
        return;
    }
    Pairs->PushBack(Pair<GFx::ASString, unsigned long>(str, ind));
}
}   // namespace f4m_1422bbcf0

// @f4 0x1422bbe00
namespace f4m_1422bbe00 {
// src: PDB 1.10.155

extern "C" void FUN_1420c6890(void*);

namespace Scaleform {
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
class ASString {
public:
    ASStringNode* pNode;
    __forceinline ASString(ASStringNode* p) : pNode(p) {
        ++pNode->RefCount;
    }
    __forceinline ASString(const ASString& o) : pNode(o.pNode) {
        ++pNode->RefCount;
    }
    __forceinline ~ASString() {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0) {
            p->ReleaseNode();
        }
    }
};
struct StringManagerBuiltins {
    uint8_t unk00[0x40];
    ASStringNode EmptyNode;
};
struct StringManager {
    uint8_t unk00[0x208];
    StringManagerBuiltins* pBuiltins;
};
}
template <class T1, class T2>
struct Pair {
    T1 First;
    T2 Second;
    __forceinline Pair(const T1& f, const T2& s) : First(f), Second(s) {}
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
template <class T>
struct ArrayDH {
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> Data;
    __forceinline void PushBack(const T& val) { Data.PushBack(val); }
};
namespace GFx {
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
    __forceinline int GetKind() const { return static_cast<int>(Flags & 0x1f); }
    __forceinline bool IsWeakRef() const { return ((Flags & (1u << 9)) >> 9) != 0; }

    uint32_t unk04;
    void* Bonus;
    unsigned long Val;
    uint8_t unk14[0x0c];

    __forceinline Value(unsigned long v) : Flags(3), Bonus(0), Val(v) {}
    __forceinline ~Value() {
        if (GetKind() > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                FUN_1420c6890(this);
            }
        }
    }
    CheckResult Convert2String(ASString& result) const;
};
class VM {
public:
    uint8_t unk00[0x10];
    StringManager* pStringManager;
    __forceinline ASString CreateEmptyString() const {
        return ASString(&pStringManager->pBuiltins->EmptyNode);
    }
};
template <class T>
class VectorBase {
public:
    class Value2StrCollector {
    public:
        void* vftable;
        VM* pVM;
        ArrayDH<Pair<ASString, unsigned long>>* Pairs;
        void Call_1422bbe00(unsigned long ind, const T& v);
    };
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<unsigned long>::Value2StrCollector::Call_1422bbe00(
    unsigned long ind, const unsigned long& v)
{
    GFx::ASString str(pVM->CreateEmptyString());
    if (!Value(v).Convert2String(str)) {
        return;
    }
    Pairs->PushBack(Pair<GFx::ASString, unsigned long>(str, ind));
}
}   // namespace f4m_1422bbe00
