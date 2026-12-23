// src/f4staging/f4blk_141aa0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141aa7840
namespace f4m_141aa7840 {
typedef unsigned short hkUint16;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // src: PC_PDB_2019 0x141aa7840
    T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkStringPtr
{
public:
    const char* m_stringAndFlag;
};

struct hkMonitorStreamFrameInfo
{
    enum AbsoluteTimeCounter
    {
        ABSOLUTE_TIME_TIMER_0 = 0,
        ABSOLUTE_TIME_TIMER_1 = 1,
        ABSOLUTE_TIME_NOT_TIMED = -1
    };

    hkMonitorStreamFrameInfo();

    hkStringPtr         m_heading;
    int                 m_indexOfTimer0;
    int                 m_indexOfTimer1;
    AbsoluteTimeCounter m_absoluteTimeCounter;
    float               m_timerFactor0;
    float               m_timerFactor1;
    int                 m_threadId;
    int                 m_frameStreamStart;
    int                 m_frameStreamEnd;
};

template hkMonitorStreamFrameInfo& hkArrayBase<hkMonitorStreamFrameInfo>::_expandOne(hkMemoryAllocator& alloc);
}   // namespace f4m_141aa7840
