// src/f4staging/f4blk_141870000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1418770c0
namespace f4m_1418770c0 {
class hkStringPtr
{
public:
    hkStringPtr(const hkStringPtr& value);

private:
    const char* m_stringAndFlag;
};

class hkaSkeleton
{
public:
    struct Partition
    {
        hkStringPtr m_name;
        short m_startBoneIndex;
        short m_numBones;
    };
};

namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class Type>
    static void constructWithCopy(Type* elements, int count, const Type& value, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x1418770c0
template <>
void hkArrayUtil::constructWithCopy<hkaSkeleton::Partition>(
    hkaSkeleton::Partition* elements, int count, const hkaSkeleton::Partition& value,
    hkTrait::TraitBool<0>)
{
    for (int index = 0; index < count; ++index)
        new (elements + index) hkaSkeleton::Partition(value);
}
}   // namespace f4m_1418770c0
