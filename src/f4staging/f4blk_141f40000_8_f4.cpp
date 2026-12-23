// src/f4staging/f4blk_141f40000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141f48640
namespace f4m_141f48640 {
// src: PC_PDB_2019 0x141f48640
// hkArrayBase<hkStringPtr>::_append: grows the capacity (at least doubling) when needed, copy-constructs the given
// strings after the existing ones and sets the size.

class hkMemoryAllocator;

struct hkResult
{
    hkResult() {}

    int m_enum;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElements, int sizeElem);

    template <class T>
    static void constructWithArray(T* t, int n, const T* a)
    {
        for (int i = 0; i < n; ++i)
            ::new (static_cast<void*>(t + i)) T(a[i]);
    }
};

class hkStringPtr
{
public:
    hkStringPtr(const hkStringPtr& strRef);

    const char* m_stringAndFlag;
};

template <class T>
class hkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3FFFFFFF; }

    void _reserve(hkMemoryAllocator& a, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(a, this, newSize, sizeof(T));
        }
    }

    void _append(hkMemoryAllocator& alloc, const T* a, int numtoinsert);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <>
void hkArrayBase<hkStringPtr>::_append(hkMemoryAllocator& alloc, const hkStringPtr* a, int numtoinsert)
{
    const int newsize = m_size + numtoinsert;
    if (newsize > getCapacity())
        _reserve(alloc, newsize);
    hkArrayUtil::constructWithArray<hkStringPtr>(m_data + m_size, numtoinsert, a);
    m_size = newsize;
}
}   // namespace f4m_141f48640
