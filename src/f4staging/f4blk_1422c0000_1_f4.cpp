// src/f4staging/f4blk_1422c0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422c1310
namespace f4m_1422c1310 {
// src: PC_PDB_2019 0x1422c1310
//
// Scaleform GFx AS3 vector support: the element comparison that a sorted vector
// uses. CompareValuePtr holds the virtual machine and the ActionScript function
// value that decides the order; Equal compares two elements by handing both,
// boxed as int values, to that function and reporting whether it says "equal".

namespace Scaleform { namespace GFx { namespace AS3 {

class VM;
class Value;

// Drops the strong reference held by a value of a reference-counted type.
void FUN_1420c6890(Value* pvalue);

class Value
{
public:
    // The boxed element kinds this unit needs.
    enum ValueType
    {
        VT_Int    = 2,
        VT_UInt   = 3,
        VT_Number = 4
    };

    explicit Value(long v);
    ~Value();

private:
    void ReleaseWeakRef();

public:
    int      Type;              // 0x00: value type tag in the low five bits
    int      Flags;             // 0x04
    uint64_t Unk08;             // 0x08
    union
    {
        long   Int32Value;      // 0x10
        double NumberValue;
        void*  pData;
    } V;
    uint64_t Unk18;             // 0x18
};

// Boxes an integer as an int value.
inline Value::Value(long v)
{
    Type = VT_Int;
    Unk08 = 0;
    V.Int32Value = v;
}

// Releases whatever the value holds: only the reference-counted types (tags
// above 9) own anything, and bit 9 marks a weak reference on those.
inline Value::~Value()
{
    if ((Type & 0x1f) > 9)
    {
        if ((uint8_t)((uint32_t)Type >> 9) & 1)
            ReleaseWeakRef();
        else
            FUN_1420c6890(this);
    }
}

namespace Impl {

// Compares two values with the given function value: 0 when they are equal.
int CompareFunct(VM& vm, const Value& funct, const Value& first, const Value& second);

}

template<class T>
class VectorBase
{
public:
    struct CompareValuePtr
    {
        VM&           Vm;       // 0x00
        const Value&  Func;     // 0x08

        bool Equal(const T* a, const T* b) const
        {
            return Impl::CompareFunct(Vm, Func, Value(*a), Value(*b)) == 0;
        }
    };
};

template bool VectorBase<long>::CompareValuePtr::Equal(const long* a, const long* b) const;

}}}
}   // namespace f4m_1422c1310

// @f4 0x1422c13c0
namespace f4m_1422c13c0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;

class Value
{
public:
    enum { kUInt = 3 };

    Value(unsigned long v) throw() : Flags(kUInt), Bonus(0), VUInt(v) {}

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    unsigned long VUInt;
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
        bool Equal(const T* a, const T* b) const;

        VM& Vm;
        const Value& Func;
    };
};

// src: PC_PDB_2019 0x1422c13c0
template <>
bool VectorBase<unsigned long>::CompareValuePtr::Equal(const unsigned long* a, const unsigned long* b) const
{
    Value vb(*b);
    Value va(*a);
    return Impl::CompareFunct(Vm, Func, va, vb) == 0;
}

}
}
}
}   // namespace f4m_1422c13c0

// @f4 0x1422c1520
namespace f4m_1422c1520 {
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
        bool Equal_1422c1520(const T* a, const T* b) const;
    };
};
}
}
}

template <>
bool Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>>::CompareValuePtr::Equal_1422c1520(
    const Scaleform::Ptr<Scaleform::GFx::ASStringNode>* a,
    const Scaleform::Ptr<Scaleform::GFx::ASStringNode>* b) const
{
    GFx::ASStringNode* pa = a->pObject;
    VM& vm = *pVM;
    return Impl::CompareFunct(vm, *Func, Value(pa), Value(b->pObject)) == 0;
}
}   // namespace f4m_1422c1520
