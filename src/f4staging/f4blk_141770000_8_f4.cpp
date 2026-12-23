// src/f4staging/f4blk_141770000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1417786c0
namespace f4m_1417786c0 {
class hkMemoryAllocator
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern void* DAT_14382a4d0[];

struct hkContainerHeapAllocator
{
};

template <class Element>
class hkArrayBase
{
public:
    ~hkArrayBase()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            int cap = (m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(Element));
            reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0)->bufFree(m_data, cap);
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int>(0x80000000);
    }

protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hknpSpaceSplitter : public hkBaseObject
{
public:
    virtual ~hknpSpaceSplitter();

    hkArray<uint16_t, hkContainerHeapAllocator> m_cells;
};

// src: PC_PDB_2019 0x1417786c0
hknpSpaceSplitter::~hknpSpaceSplitter()
{
}
}   // namespace f4m_1417786c0
