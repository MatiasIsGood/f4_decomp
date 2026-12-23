// src/f4staging/f4blk_1419c0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419caed0
namespace f4m_1419caed0 {
// src: Havok (hkLocalArray<T>, an hkArray whose buffer comes from the thread's LIFO stack)
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity, "hkLocalArray") : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
            this->m_size = 0;
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

// src: PC_PDB_2019 0x1419caed0
void objectCopierPadUp(hkStreamWriter* w, int pad)
{
    int o = w->tell();
    hkLocalArray<char> buf(pad);
    buf.setSize(pad, 0);
    if (o & (pad - 1))
    {
        w->write(buf.begin(), pad - (o & (pad - 1)));
    }
}
}   // namespace f4m_1419caed0
