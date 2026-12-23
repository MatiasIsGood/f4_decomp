// src/f4staging/f4blk_1422b0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1422bc020
namespace f4m_1422bc020 {
// src: PDB 1.10.155

namespace Scaleform {
template <class T>
class Ptr {
public:
    T* pObject;
};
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
template <class T>
class VectorBase {
public:
    class Value2StrCollector {
    public:
        void* vftable;
        void* pVM;
        ArrayDH<Pair<ASString, unsigned long>>* Pairs;
        void Call_1422bc020(unsigned long ind, const T& v);
    };
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>>::Value2StrCollector::Call_1422bc020(
    unsigned long ind, const Scaleform::Ptr<Scaleform::GFx::ASStringNode>& v)
{
    GFx::ASString str(v.pObject);
    Pairs->PushBack(Pair<GFx::ASString, unsigned long>(str, ind));
}
}   // namespace f4m_1422bc020

// @f4 0x1422bc0a0
namespace f4m_1422bc0a0 {
// src: PDB 1.10.155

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
public:
    uint8_t unk00[0x20];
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
        void Call_1422bc0a0(unsigned long ind, const T& v);
    };
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::Value2StrCollector::Call_1422bc0a0(
    unsigned long ind, const Scaleform::GFx::AS3::Value& v)
{
    GFx::ASString str(pVM->CreateEmptyString());
    if (v.Convert2String(str)) {
        Pairs->PushBack(Pair<GFx::ASString, unsigned long>(str, ind));
    }
}
}   // namespace f4m_1422bc0a0
