// src/f4staging/f4blk_1422b0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422b3c00
namespace f4m_1422b3c00 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    char pad00[0x18];
    unsigned int RefCount; // +0x18

    void AddRef() { ++RefCount; }
    void ReleaseNode();
};

class ASStringPtr {
public:
    ASStringNode* pNode;

    ASStringPtr(const ASStringPtr& o) {
        if (o.pNode)
            o.pNode->AddRef();
        pNode = o.pNode;
    }
    ~ASStringPtr() {
        if (pNode) {
            if (--pNode->RefCount == 0)
                pNode->ReleaseNode();
        }
    }
    ASStringPtr& operator=(const ASStringPtr& o) {
        if (o.pNode)
            o.pNode->AddRef();
        ASStringNode* old = pNode;
        if (old) {
            if (--old->RefCount == 0)
                old->ReleaseNode();
        }
        pNode = o.pNode;
        return *this;
    }
};

template <class T>
__forceinline void Swap(T& a, T& b) {
    T tmp(a);
    a = b;
    b = tmp;
}

class Arr_1422b3c00 {
public:
    ASStringPtr* Data; // +0x00
    unsigned __int64 Size; // +0x08

    void Reverse_1422b3c00();
};

void Arr_1422b3c00::Reverse_1422b3c00() {
    __int64 j = static_cast<__int64>(Size) - 1;
    for (__int64 i = 0; i < j; ++i, --j) {
        Swap(Data[i], Data[j]);
    }
}

}
}
}   // namespace f4m_1422b3c00

// @f4 0x1422b3ee0
namespace f4m_1422b3ee0 {
namespace Scaleform {

typedef size_t UPInt;

class MemoryHeap;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorDH {};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH {
    T* Data;
    UPInt Size;
    SizePolicy Policy;
    MemoryHeap* pHeap;
};

template <class ArrayData>
class ArrayBase {
public:
    void RemoveAt(UPInt index);

    UPInt GetSize() const { return Data.Size; }

    ArrayData Data;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > {
public:
    T& operator[](UPInt index) { return this->Data.Data[index]; }
};

namespace GFx {

class ASStringManager;

class ASStringNode {
public:
    void ReleaseNode();

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    const char* pData;
    ASStringManager* pManager;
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
    void Assign(const Value& other);

    Value& operator=(const Value& other) {
        Assign(other);
        return *this;
    }

    unsigned long Flags;
    void* Bonus;
    void* pValue;
    void* pValueExtra;
};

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

    void ThrowSecurityError(const Error& e);
};

class ArrayBase {
public:
    VM& GetVM() const { return VMRef; }

    bool CheckFixed() const {
        if (Fixed) {
            VM& vm = GetVM();
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }

    void* pUnknown00;
    bool Fixed;
    VM& VMRef;
};

template <class T>
class VectorBase : public ArrayBase {
public:
    template <class U>
    void Shift(U& result) {
        if (CheckFixed() && ValueA.GetSize() != 0) {
            result = ValueA[0];
            ValueA.RemoveAt(0);
        }
    }

    ArrayDH<T> ValueA;
};

// src: PC_PDB_2019 0x1422b3ee0
template void VectorBase<Value>::Shift<Value>(Value& result);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422b3ee0
