// src/f4staging/f4blk_1422c0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1422cbf40
namespace f4m_1422cbf40 {
extern "C" void FUN_1420c6b30(void* v);
extern "C" void FUN_1420c6890(void* v);
extern "C" void FUN_142254800(void* arr, const void* heap, size_t newCap);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint64_t f00[3];
    uint32_t RefCount;
    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;
    __forceinline ~ASString()
    {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0) {
            p->ReleaseNode();
        }
    }
};

namespace AS3 {

class Value {
public:
    struct FlagBits {
        uint32_t Kind : 5;
        uint32_t Unused : 4;
        uint32_t WeakRef : 1;
    };
    union {
        uint32_t Flags;
        FlagBits Bits;
    };
    uint32_t Pad04;
    void* Bonus;
    union {
        long i32;
        unsigned long u32;
        double f64;
        void* ptr;
    } value;
    uint64_t Extra;

    __forceinline Value() : Flags(0), Bonus(nullptr) {}
    __forceinline ~Value()
    {
        uint32_t f = Flags;
        if (static_cast<int>(f & 0x1F) > 9) {
            if (static_cast<uint8_t>(f >> 9) & 1) {
                FUN_1420c6b30(this);
            } else {
                FUN_1420c6890(this);
            }
        }
    }
};

class VM {
public:
    enum ErrorID {
        eCheckTypeFailedError = 0x40A,
        eFixedRangeError = 0x466
    };
    class Error {
    public:
        int32_t ID;
        ASString Message;
        Error(ErrorID id, VM& vm);
    };
    void ThrowSecurityError(const Error& e);
    void ThrowUninitializedError(const Error& e);
};

namespace ClassTraits {
class Traits {
public:
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void vf48();
    virtual void vf50();
    virtual bool Coerce(const Value& value, Value& result) const;
};
} // namespace ClassTraits

struct ArrayDataDH_PB {
    double* Data;
    size_t Size;
    size_t Capacity;
    const void* pHeap;

    __forceinline void ResizeNoConstruct(size_t newSize)
    {
        size_t oldSize = Size;
        const void* heap = pHeap;
        if (newSize < oldSize) {
            if (newSize < (Capacity >> 1)) {
                FUN_142254800(this, heap, newSize);
            }
        } else if (newSize > Capacity) {
            FUN_142254800(this, heap, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    __forceinline void PushBack(double val)
    {
        ResizeNoConstruct(Size + 1);
        ::new (Data + Size - 1) double(val);
    }
};

template <typename T>
class VectorBase {
public:
    uint64_t vtable;
    bool Fixed;
    VM* pVM;
    ArrayDataDH_PB V;

    void PushBack(unsigned int argc, const Value* argv, const ClassTraits::Traits& tr);
};

template <>
void VectorBase<double>::PushBack(unsigned int argc, const Value* argv, const ClassTraits::Traits& tr)
{
    if (Fixed) {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eFixedRangeError, vm));
    }
    if (Fixed) {
        return;
    }

    for (unsigned int i = 0; i < argc; ++i) {
        Value v;
        if (!tr.Coerce(argv[i], v)) {
            VM& vm = *pVM;
            vm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, vm));
            return;
        }
        V.PushBack(v.value.f64);
    }
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422cbf40
