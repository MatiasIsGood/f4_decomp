// src/f4staging/f4blk_141f00000_1_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f013f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f013f0 {
// src: Havok 2014 SDK Common/Base/Container/FreeListArray/hkFreeListArray.inl:23-26 (destructor -> clear -> _clear(CanNotCheckForEmpty), line 41-60),
//      Common/Base/Container/BitField/hkBitField.h/.inl (hkLocalBitField), Common/Base/Container/LocalArray/hkLocalArray.h; layouts from PDB (hklayout 0x141f013f0)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

struct hkBitFieldValue { enum Initialized { ZERO = 0, ONE = 1 }; };

template <class T0>
class hkLocalArray : public hkArray<T0>
{
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = (capacity ? hkAllocateStack<T0>(capacity) : 0);
        this->m_capacityAndFlags = capacity | hkArray<T0>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline hkBool wasReallocated() const { return m_localMemory != this->m_data; }
    __forceinline ~hkLocalArray()
    {
        if (wasReallocated() != true)
        {
            hkArray<T0>::clear();
        }
        hkDeallocateStack<T0>(m_localMemory, m_initialCapacity);
    }
    T0* m_localMemory;
    int m_initialCapacity;
};

template <class Storage>
struct hkBitFieldStorage
{
    __forceinline hkBitFieldStorage(int startBit, int numBits) : m_words((numBits + 31) >> 5), m_numBits(numBits)
    {
        m_words.setSize((numBits + 31) >> 5);
    }
    __forceinline int getSize() const { return m_numBits; }
    __forceinline int getOffset() const { return 0; }
    Storage m_words;
    int m_numBits;
};

template <class Storage>
class hkBitFieldBase
{
public:
    __forceinline hkBitFieldBase(int numBits, hkBitFieldValue::Initialized initialValue) : m_storage(0, numBits)
    {
        assignAll(initialValue);
    }
    inline ~hkBitFieldBase() {}
    __forceinline void assignAll(int bitVal)
    {
        hkString::memSet4(m_storage.m_words.begin(), -bitVal, m_storage.m_words.getSize());
    }
    __forceinline int getSize() const { return m_storage.getSize(); }
    __forceinline int get(int index) const
    {
        const int wordIdx = (index >> 5) - m_storage.getOffset();
        return ((m_storage.m_words[wordIdx] >> (index & 31)) & 1);
    }
    __forceinline void set(int index)
    {
        const int wordIdx = (index >> 5) - m_storage.getOffset();
        m_storage.m_words[wordIdx] |= (1 << (index & 31));
    }
    Storage m_storage;
};
typedef hkBitFieldBase< hkBitFieldStorage< hkLocalArray<hkUint32> > > hkLocalBitField;

namespace hkcdPlanarSolid
{
    struct ArrayIdDiscriminant {};
    struct ArraySlot { unsigned int m_offset; unsigned int m_size; };
}

template <typename T>
struct hkDefaultFreeListArrayOperations
{
    __forceinline static void setEmpty(T& element, hkUint32 next) { (hkUint32&)element = next; }
    __forceinline static hkUint32 getNext(const T& element) { return (hkUint32&)element; }
};

template <typename VALUE_TYPE>
struct hkFreeListArrayElement { VALUE_TYPE m_pod; };

template <typename VALUE_TYPE, typename INDEX_TYPE, int GROWTH, typename OPERATIONS = hkDefaultFreeListArrayOperations<VALUE_TYPE> >
struct hkFreeListArray
{
    typedef hkFreeListArrayElement<VALUE_TYPE> ElementAsPod;
    __forceinline ~hkFreeListArray() { clear(); }
    __forceinline void clear()
    {
        hkLocalBitField isElementFree(m_elements.getSize(), hkBitFieldValue::ZERO);
        while (m_firstFree != -1)
        {
            isElementFree.set(m_firstFree);
            m_firstFree = OPERATIONS::getNext((VALUE_TYPE&)m_elements[m_firstFree]);
        }
        for (int i = 0; i < isElementFree.getSize(); ++i)
        {
            if (!isElementFree.get(i))
            {
                ((VALUE_TYPE&)m_elements[i]).~VALUE_TYPE();
            }
        }
        m_elements.clear();
    }
    hkArray<ElementAsPod> m_elements;
    hkInt32 m_firstFree;
};

typedef hkFreeListArray<hkcdPlanarSolid::ArraySlot, hkHandle<unsigned int, 4294967295u, hkcdPlanarSolid::ArrayIdDiscriminant>, 128, hkDefaultFreeListArrayOperations<hkcdPlanarSolid::ArraySlot> > hkcdPlanarSolidArrayList;
template hkcdPlanarSolidArrayList::~hkFreeListArray();
}   // namespace f4m_141f013f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
