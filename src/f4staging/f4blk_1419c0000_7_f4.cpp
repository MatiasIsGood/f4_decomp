// src/f4staging/f4blk_1419c0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1419c7b50
namespace f4m_1419c7b50 {
class hkStringPtr
{
public:
    hkStringPtr();

private:
    const char* m_stringAndFlag;
};

class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x1419c7b50
template <>
hkStringPtr& hkArray<hkStringPtr, hkContainerHeapAllocator>::expandOne()
{
    const int capacityMask = 0x3fffffff;
    if (m_size == (m_capacityAndFlags & capacityMask))
        hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(hkStringPtr));
    new (m_data + m_size) hkStringPtr;
    return m_data[m_size++];
}
}   // namespace f4m_1419c7b50
