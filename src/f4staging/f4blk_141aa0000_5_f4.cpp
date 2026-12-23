// src/f4staging/f4blk_141aa0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141aa56f0
namespace f4m_141aa56f0 {
class hkStringPtr
{
public:
    hkStringPtr(const hkStringPtr& value);

private:
    const char* m_string;
};

class hkMonitorStreamColorTable
{
public:
    struct ColorPair
    {
        hkStringPtr m_colorName;
        unsigned int m_color;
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
    static void destruct(Type* elements, int count, hkTrait::TraitBool<0>);

    template <class Type>
    static void constructWithCopy(Type* elements, int count, const Type& value, hkTrait::TraitBool<0>);
};


// src: PC_PDB_2019 0x141aa56f0
template <>
void hkArrayUtil::constructWithCopy<hkMonitorStreamColorTable::ColorPair>(
    hkMonitorStreamColorTable::ColorPair* elements, int count, const hkMonitorStreamColorTable::ColorPair& value, hkTrait::TraitBool<0>)
{
    for (int index = 0; index < count; ++index)
        new (elements + index) hkMonitorStreamColorTable::ColorPair(value);
}
}   // namespace f4m_141aa56f0
