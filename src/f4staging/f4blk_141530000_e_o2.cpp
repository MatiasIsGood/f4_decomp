// src/f4staging/f4blk_141530000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14153e510
namespace f4m_14153e510 {
// src: Havok SDK (hkMemoryAllocator virtual order)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);           // 0x20
};

extern hkMemoryAllocator DAT_14382a4d0;     // hkContainerHeapAllocator::s_alloc

template <class T>
class hkArray;

// src: Havok SDK (hkArray layout and flags)
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    void clearAndDeallocate()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            hkMemoryAllocator& allocator = DAT_14382a4d0;
            allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    void removeAtAndCopy(int, int);
    void FUN_14153e510(int count);

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0C
};

struct Group_14153e510
{
    hkArray<uint16_t> items;    // 0x00
    void* extra;                // 0x10
};

template <class T>
void hkArray<T>::FUN_14153e510(int numElemsToRemove)
{
    T* ptr = m_data + m_size - numElemsToRemove;
    for (int i = numElemsToRemove - 1; i >= 0; i--)
        ptr[i].items.clearAndDeallocate();
    m_size -= numElemsToRemove;
}
template void hkArray<Group_14153e510>::FUN_14153e510(int);
}   // namespace f4m_14153e510
