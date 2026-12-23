// src/f4staging/f4blk_1421a0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <math.h>

// @f4 0x1421a13b0
namespace f4m_1421a13b0 {
// src: PC_PDB_2019 0x1421a13b0

namespace Scaleform {

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    size_t Capacity;
};

template<class T, int SID> struct AllocatorDH
{
    static void Construct(T* p, const T& v) { new (p) T(v); }
};

template<class T, class Allocator, class Policy> struct ArrayDataBase
{
    typedef T ValueType;
    T* Data;
    size_t Size;
    size_t Pad0;
    const void* pHeap;
    Policy Pol;

    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
};

template<class T, class Allocator, class Policy> struct ArrayDataDH : ArrayDataBase<T, Allocator, Policy>
{
    typedef ArrayDataBase<T, Allocator, Policy> BaseType;

    void Resize(size_t newSize)
    {
        size_t oldSize = this->Size;
        BaseType::ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
            Allocator::Construct(this->Data + oldSize, ValueType());
    }
    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template<class DataType> class ArrayBase
{
protected:
    DataType D;
public:
    void Clear() { D.ResizeNoConstruct(D.pHeap, 0); }
    size_t GetSize() const { return D.Size; }
    const typename DataType::ValueType& operator[](size_t i) const { return D.Data[i]; }
    void PushBack(const typename DataType::ValueType& v) { D.PushBack(v); }
};

template<class T, int SID = 0, class Policy = ArrayDefaultPolicy> class ArrayDH
    : public ArrayBase< ArrayDataDH<T, AllocatorDH<T, SID>, Policy> >
{
};

namespace GFx { namespace AS3 {

class Value
{
private:
    void AddRefInternal() const throw();
    void AddRefWeakRef() const throw();
public:
    unsigned int Flags;
    unsigned int Pad;
    unsigned long long D0;
    unsigned long long D1;
    unsigned long long D2;

    bool IsWeakRef() const
    {
        unsigned int hi = Flags >> 9;
        return (hi & 1) != 0;
    }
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

    Value(const Value& o)
        : Flags(o.Flags), D0(o.D0), D1(o.D1), D2(o.D2)
    {
        o.AddRef();
    }
    Value() : Flags(0), D0(0), D1(0), D2(0) {}
};

namespace Instances {

class Function
{
private:
    char pad[0x48];
    Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> StoredScopeStack;
    void StoreScopeStack(unsigned __int64 baseSSInd,
                         Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> const& ss);
};

void Function::StoreScopeStack(unsigned __int64 baseSSInd,
                               Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> const& ss)
{
    StoredScopeStack.Clear();
    const size_t size = ss.GetSize();
    for (size_t i = baseSSInd; i < size; ++i)
        StoredScopeStack.PushBack(ss[i]);
}

} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421a13b0

// @f4 0x1421a1b60
namespace f4m_1421a1b60 {
struct StringRef_1421a1b60 {
    void* data;
};

struct Owner_1421a1b60 {
    uint8_t unk00[0x208];
    void* unk208;
};

struct Result_1421a1b60 {
    void* data;
};

int FUN_1421ac6b0(void* str);
void* FUN_1421acc00(void* str, int start, int end);

Result_1421a1b60* FUN_1421a1b60(Result_1421a1b60* result, Owner_1421a1b60* owner, void* str, int start, int length)
{
    if (length == 0) {
        void* p = (uint8_t*)owner->unk208 + 0x40;
        result->data = p;
        ++*(int*)((uint8_t*)p + 0x18);
        return result;
    }

    if (start < 0)
        start = 0;

    int total = FUN_1421ac6b0(str);
    void* p;
    if (start >= total) {
        p = (uint8_t*)owner->unk208 + 0x40;
    } else {
        if (length < 0 || start + length > total)
            length = total - start;
        p = FUN_1421acc00(str, start, start + length);
    }
    result->data = p;
    ++*(int*)((uint8_t*)p + 0x18);
    return result;
}
}   // namespace f4m_1421a1b60

// @f4 0x1421a1e50
namespace f4m_1421a1e50 {
namespace Scaleform {
namespace GFx {
namespace NumberUtil {
double POSITIVE_INFINITY();
}
}
}

extern "C" double fabs(double);
extern "C" double ceil(double);
extern "C" double floor(double);
extern double DAT_142ec3af8;

double FUN_1421a1e50(double x)
{
    union {
        double value;
        uint64_t bits;
    } bx;
    bx.value = x;
    if ((bx.bits & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL ||
        fabs(x) > DAT_142ec3af8)
        return Scaleform::GFx::NumberUtil::POSITIVE_INFINITY();
    if (x > 0.0)
        return floor(x);
    return ceil(x);
}
}   // namespace f4m_1421a1e50

// @f4 0x1421a1ea0
namespace f4m_1421a1ea0 {
double FUN_1421a1ea0(double year)
{
    double quarter = floor((year - 1969.0) * 0.25);
    double days = quarter + (year - 1970.0) * 365.0;
    days -= floor((year - 1901.0) / 100.0);
    double leap = floor((year - 1601.0) / 400.0);
    return days * 86400000.0 + leap * 86400000.0;
}
}   // namespace f4m_1421a1ea0

// @f4 0x1421a1f50
namespace f4m_1421a1f50 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern double DAT_142ec3ad8;
extern "C" double fmod(double, double);

double FUN_1421a1f50(double time)
{
    double remainder = fmod(time, DAT_142ec3ad8);
    if (remainder < 0.0)
        remainder += DAT_142ec3ad8;
    return remainder;
}
}   // namespace f4m_1421a1f50
