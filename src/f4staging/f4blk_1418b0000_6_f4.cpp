// src/f4staging/f4blk_1418b0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1418b6550
namespace f4m_1418b6550 {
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
    // src: PC_PDB_2019 0x1418b6550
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

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator;

template<typename OPS, typename Allocator>
class hkCachedHashMap
{
public:
    hkCachedHashMap(OPS ops = OPS());

    void* m_elem;
    int   m_numElems;
    int   m_hashMod;
    OPS   m_ops;
};

class hkbAssetBundle;

class hkbBehaviorLinkingUtils
{
public:
    struct BundleBindingInfo
    {
        hkbAssetBundle*                                                   m_bundle;
        hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_nameMap;
    };
};

template hkbBehaviorLinkingUtils::BundleBindingInfo& hkArrayBase<hkbBehaviorLinkingUtils::BundleBindingInfo>::_expandOne(hkMemoryAllocator& alloc);
}   // namespace f4m_1418b6550

// @f4 0x1418b6c20
namespace f4m_1418b6c20 {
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
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline T& _expandOne(hkMemoryAllocator& alloc)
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

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator;

template<typename OPS, typename Allocator>
class hkCachedHashMap
{
public:
    hkCachedHashMap(OPS ops = OPS());

    void* m_elem;
    int   m_numElems;
    int   m_hashMod;
    OPS   m_ops;
};

class hkbAssetBundle;

class hkbBehaviorLinkingUtils
{
public:
    struct BundleBindingInfo
    {
        hkbAssetBundle*                                                   m_bundle;
        hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_nameMap;
    };
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return DAT_14382a4d0;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1418b6c20
    T& expandOne()
    {
        return this->_expandOne(Allocator::get(this));
    }
};

template hkbBehaviorLinkingUtils::BundleBindingInfo& hkArray<hkbBehaviorLinkingUtils::BundleBindingInfo, hkContainerHeapAllocator>::expandOne();
}   // namespace f4m_1418b6c20
