// src/f4staging/f4blk_141f00000_1_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f017b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f017b0 {
// src: rebuilt from the listing and PDB layouts; hkLocalArray, hkBitFieldStorage and hkFreeListArray::clear ported from Havok 2014 SDK (Common/Base/Container/LocalArray/hkLocalArray.h:21-64, BitField/hkBitField.h:33-90 and .inl:21-33,176-181, FreeListArray/hkFreeListArray.inl:30-70)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

// src: Havok 2014.1 hkLocalArray.h:21-64 (HK_FORCE_INLINE ctor :33, wasReallocated :47, dtor :53)
template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
        this->m_capacityAndFlags = capacity | hkArray<T, hkContainerHeapAllocator>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline bool wasReallocated() const
    {
        return m_localMemory != this->m_data;
    }
    __forceinline ~hkLocalArray() throw()
    {
        if (wasReallocated() != true)
        {
            hkArray<T, hkContainerHeapAllocator>::clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }
    T* m_localMemory;
    int m_initialCapacity;
};

// src: Havok 2014.1 hkBitField.h:33-90 (hkBitFieldStorage ctor :46); the game calls its destructor out of line
template <class T0>
struct hkBitFieldStorage
{
    __forceinline hkBitFieldStorage(int startBit, int numBits)
        : m_words((numBits + 31) >> 5), m_numBits(numBits)
    {
        m_words.setSize((numBits + 31) >> 5);
    }
    ~hkBitFieldStorage() throw();
    T0 m_words;
    int m_numBits;
};

template<class T0> struct hkDefaultFreeListArrayOperations
{
    __forceinline static unsigned int getNext(const T0& element) { return (unsigned int&)element; }
};
template<class T0> struct hkFreeListArrayElement { T0 m_pod; };

// src: Havok 2014.1 hkFreeListArray.h / .inl (dtor :17, clear :30, _clear(CanNotCheckForEmpty) :36-56)
template<class T0, class T1, int V2, class T3> struct hkFreeListArray
{
    __forceinline ~hkFreeListArray() throw() { clear(); }
    __forceinline void clear()
    {
        hkBitFieldStorage<hkLocalArray<unsigned int> > isElementFree(0, m_elements.getSize());
        hkString::memSet4(isElementFree.m_words.begin(), 0, isElementFree.m_words.getSize());
        while (m_firstFree != -1)
        {
            isElementFree.m_words[(m_firstFree >> 5)] |= (1 << (m_firstFree & 31));
            m_firstFree = T3::getNext((T0&)m_elements[m_firstFree]);
        }
        m_elements.clear();
    }
    hkArray<hkFreeListArrayElement<T0>,hkContainerHeapAllocator> m_elements;
    int m_firstFree;
};

namespace hkcdPlanarGeometryPrimitives {
    template<int V0> class __declspec(novtable) Collection : public hkReferencedObject
    {
    public:
        virtual ~Collection() throw() {}
        hkArray<int,hkContainerHeapAllocator> m_storage;
        unsigned int m_primaryBitmap;
        unsigned int m_secondaryBitmaps[26];
        unsigned int m_freeBlocks[26][32];
    };
}
// layout from PDB (hkcdPlanarSolid::ArrayMgr, size 0xda8)
class hkcdPlanarSolid
{
public:
    struct ArraySlot { unsigned int m_offset; unsigned int m_size; };
    struct __declspec(novtable) ArrayMgr : public hkcdPlanarGeometryPrimitives::Collection<28>
    {
        virtual ~ArrayMgr() throw();
        hkFreeListArray<hkcdPlanarSolid::ArraySlot, int, 128, hkDefaultFreeListArrayOperations<hkcdPlanarSolid::ArraySlot> > m_arrays;
    };
};

hkcdPlanarSolid::ArrayMgr::~ArrayMgr() throw()
{
}
}   // namespace f4m_141f017b0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
