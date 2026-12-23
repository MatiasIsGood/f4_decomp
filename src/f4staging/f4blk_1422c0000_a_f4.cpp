// src/f4staging/f4blk_1422c0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422ca180
namespace f4m_1422ca180 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    unsigned long Flags;
    uint64_t Bonus;
    uint64_t V1;
    uint64_t V2;

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), V1(other.V1), V2(other.V2)
    {
        other.AddRef();
    }

    ~Value()
    {
        Release();
    }

private:
    void AddRef() const {
        int f = static_cast<int>(Flags);
        if ((f & 0x1f) > 9) {
            if (static_cast<uint8_t>(static_cast<uint32_t>(f) >> 9) & 1) {
                AddRefWeakRef();
            } else {
                AddRefInternal();
            }
        }
    }

    void Release() {
        int f = static_cast<int>(Flags);
        if ((f & 0x1f) > 9) {
            if (static_cast<uint8_t>(static_cast<uint32_t>(f) >> 9) & 1) {
                ReleaseWeakRef();
            } else {
                ReleaseInternal();
            }
        }
    }

    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();
    void ReleaseInternal();
};

class ArrayBase {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

} // namespace AS3
} // namespace GFx

struct ArrayDefaultPolicy {};

template <class T, int SID>
struct AllocatorDH {};

template <class T, class Alloc, class SizePolicy>
struct ArrayDataDH {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

template <class ArrayData>
class ArrayBase {
public:
    ArrayData Data;
    void InsertAt(unsigned __int64 index, const GFx::AS3::Value& val);
};

template <class T, int SID, class SizePolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > {
};

namespace GFx {
namespace AS3 {

template <class T>
class VectorBase : public ArrayBase {
protected:
    Scaleform::ArrayDH<T, 2, Scaleform::ArrayDefaultPolicy> ValueA;

    void Insert(unsigned __int64 pos, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x1422ca180
template <>
void VectorBase<Value>::Insert(unsigned __int64 pos, unsigned int argc, const Value* argv)
{
    for (unsigned __int64 i = 0; i < argc; ++i) {
        ValueA.InsertAt(pos + i, Value(argv[i]));
    }
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422ca180
