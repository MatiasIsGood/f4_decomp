// src/f4staging/f4blk_141870000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14187cd80
namespace f4m_14187cd80 {
// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// hkContainerHeapAllocator::s_alloc
class hkContainerHeapAllocatorImpl : public hkMemoryAllocator
{
public:
    virtual ~hkContainerHeapAllocatorImpl();
};
extern hkContainerHeapAllocatorImpl DAT_14382a4d0;

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// src: Havok (hkArray layout and flags; non-POD items are destroyed back to front, then the buffer freed)
template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    __forceinline ~hkArray()
    {
        clearAndDeallocate();
    }

    static __forceinline void destruct(T* items, int numItems)
    {
        for (int i = numItems - 1; i >= 0; --i)
            items[i].~T();
    }

    __forceinline void clearAndDeallocate()
    {
        destruct(m_data, m_size);
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;              // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0C
};

// src: Havok (hkBaseObject)
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

// src: Havok (hkReferencedObject)
class __declspec(novtable) hkReferencedObject : public hkBaseObject
{
public:
    virtual ~hkReferencedObject() {}

    int16_t  m_referenceCount;   // 08
    uint16_t m_memSizeAndFlags;  // 0a
};

// src: PC_PDB_2019 (hkbHandIkDriver)
class __declspec(novtable) hkbHandIkDriver : public hkReferencedObject
{
public:
    // src: PC_PDB_2019 (hkbHandIkDriver::InternalHandData, 0xf0 bytes; its own destructor is out of line)
    struct InternalHandData
    {
        ~InternalHandData() throw();

        float m_values[60];
    };

    virtual ~hkbHandIkDriver();

    hkArray<InternalHandData, hkContainerHeapAllocator> m_internalHandData;  // 10
    bool m_isSetUp;                                                          // 20
};

// src: PC_PDB_2019 0x14187cd80
hkbHandIkDriver::~hkbHandIkDriver()
{
}
}   // namespace f4m_14187cd80
