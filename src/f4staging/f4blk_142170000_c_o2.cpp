// src/f4staging/f4blk_142170000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14217c800
namespace f4m_14217c800 {
// src: PC_PDB_2019 0x14217c800
namespace Scaleform {
namespace GFx {
namespace AS3 {

typedef long SInt32;
typedef unsigned long UInt32;
typedef size_t UPInt;

namespace Alg {
template <class T>
inline T Max(T a, T b) { return (a > b) ? a : b; }
template <class T>
inline T Min(T a, T b) { return (a < b) ? a : b; }
} // namespace Alg

class Object;

class CheckResult {
public:
    CheckResult(bool v) : Result(v) {}
    operator bool() const { return Result; }

    bool Result;
};

class Value {
public:
    CheckResult Convert2Int32(SInt32& result) const;
    CheckResult Convert2UInt32(UInt32& result) const;
    void Pick(Object* v);

    unsigned long Flags;
    void* Bonus;
    void* value[2];
};

class Traits {
public:
    void* Alloc() const;
};

namespace InstanceTraits {
class Traits : public AS3::Traits {};
}

class Object {
public:
    void* vtable;
    uint8_t gcData[0x20];
    InstanceTraits::Traits* pTraits;
    uint8_t objectData[0x10];

    InstanceTraits::Traits& GetInstanceTraits() const { return *pTraits; }
};

namespace Impl {
class SparseArray {
public:
    void CutMultipleAt(UPInt ind, UPInt num, SparseArray* retArr);
    void Insert(UPInt pos, unsigned num, const Value* vals);

    UPInt Length;
};
}

namespace Instances {
namespace fl {

class Array : public Object {
public:
    void AS3splice(Value& result, unsigned argc, const Value* const argv) throw();

protected:
    Array(InstanceTraits::Traits& t);

public:
    Impl::SparseArray SA;
};

// Array.splice(): removes deleteCount elements at startIndex (returned as a new array) and inserts the
// remaining arguments there.
void Array::AS3splice(Value& result, unsigned argc, const Value* const argv) throw()
{
    SInt32 startIndex = 0;
    if (argc != 0) {
        if (!argv[0].Convert2Int32(startIndex))
            return;
        if (startIndex < 0)
            startIndex += static_cast<SInt32>(SA.Length);
    }
    startIndex = Alg::Max<SInt32>(0, startIndex);

    UInt32 deleteCount = static_cast<UInt32>(SA.Length);
    if (argc > 1) {
        if (!argv[1].Convert2UInt32(deleteCount))
            return;
    } else {
        deleteCount -= startIndex;
    }

    InstanceTraits::Traits& itr = GetInstanceTraits();
    Array* deleted = new (itr.Alloc()) Array(itr);
    result.Pick(deleted);
    UPInt num = static_cast<UPInt>(deleteCount);
    UPInt ind = static_cast<UPInt>(startIndex);
    SA.CutMultipleAt(ind, num, deleted ? &deleted->SA : 0);

    if (argc > 2) {
        UPInt size = SA.Length;
        startIndex = Alg::Min<SInt32>(static_cast<SInt32>(size), startIndex);
        SA.Insert(startIndex, argc - 2, argv + 2);
    }
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14217c800
