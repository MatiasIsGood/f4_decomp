// src/f4staging/f4blk_141da0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x141daaa60
namespace f4m_141daaa60 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    __forceinline void addReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (oldValue & 0xffff0000) | ((oldValue + 1) & 0x0000ffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    union
    {
        mutable volatile long m_memSizeAndRefCount;
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

template <class TYPE>
class hkRefPtr
{
public:
    __forceinline hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }

    TYPE* m_pntr;
};

class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

class hkStringPtr
{
public:
    hkStringPtr(const hkStringPtr& strRef);

    const char* m_stringAndFlag;
};

class hkRootLevelContainer
{
public:
    class NamedVariant
    {
    public:
        __forceinline NamedVariant(const NamedVariant& other)
            : m_name(other.m_name), m_className(other.m_className), m_variant(other.m_variant)
        {
        }

        hkStringPtr m_name;
        hkStringPtr m_className;
        hkRefVariant m_variant;
    };
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff
    };

    int getCapacity() const { return m_capacityAndFlags & static_cast<int>(CAPACITY_MASK); }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141daaa60
template <>
void hkArrayBase<hkRootLevelContainer::NamedVariant>::_pushBack(hkMemoryAllocator& alloc,
                                                               const hkRootLevelContainer::NamedVariant& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, sizeof(hkRootLevelContainer::NamedVariant));
    new (&m_data[m_size]) hkRootLevelContainer::NamedVariant(t);
    m_size++;
}
}   // namespace f4m_141daaa60
