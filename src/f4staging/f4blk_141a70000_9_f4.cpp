// src/f4staging/f4blk_141a70000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141a79000
namespace f4m_141a79000 {
class hkMemoryAllocator;

// src: Havok (hkResult)
struct hkResult
{
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

    template <typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    template <typename T>
    static void constructWithArray(T* t, int n, const T* tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            new (&t[i]) T(tcopy[i]);
        }
    }
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline hkArray& operator=(const hkArray& a)
    {
        _copyFromArray(Allocator::get(this), a);
        return *this;
    }

    __forceinline void _copyFromArray(hkMemoryAllocator& alloc, const hkArray& a)
    {
        int oldSize = m_size;
        int size = a.getSize();
        int copiedSize = size > oldSize ? oldSize : size;
        if (getCapacity() < size)
        {
            int capacity2 = 2 * getCapacity();
            hkArrayUtil::_reserve(alloc, this, size < capacity2 ? capacity2 : size, sizeof(T));
        }
        hkArrayUtil::copy(m_data, a.m_data, copiedSize);
        hkArrayUtil::constructWithArray(m_data + copiedSize, size - copiedSize, a.m_data + copiedSize);
        m_size = size;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (hkBool)
class hkBool
{
public:
    char m_bool;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}

    unsigned int m_memSizeAndRefCount;
};

class hkbSequencedData : public hkReferencedObject
{
public:
    hkbSequencedData() {}
};

class hkbBoolVariableSequencedData : public hkbSequencedData
{
public:
    struct Sample
    {
        float m_time;
        hkBool m_value;
    };

    hkbBoolVariableSequencedData(const hkbBoolVariableSequencedData& data);

    hkArray<Sample> m_samples;  // +0x10
    int m_variableIndex;        // +0x20
};

// src: PC_PDB_2019 0x141a79000
hkbBoolVariableSequencedData::hkbBoolVariableSequencedData(const hkbBoolVariableSequencedData& data)
    : m_variableIndex(data.m_variableIndex)
{
    m_samples = data.m_samples;
}
}   // namespace f4m_141a79000

// @f4 0x141a79280
namespace f4m_141a79280 {
class hkMemoryAllocator;

// src: Havok (hkResult)
struct hkResult
{
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

    template <typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    template <typename T>
    static void constructWithArray(T* t, int n, const T* tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            new (&t[i]) T(tcopy[i]);
        }
    }
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline hkArray& operator=(const hkArray& a)
    {
        _copyFromArray(Allocator::get(this), a);
        return *this;
    }

    __forceinline void _copyFromArray(hkMemoryAllocator& alloc, const hkArray& a)
    {
        int oldSize = m_size;
        int size = a.getSize();
        int copiedSize = size > oldSize ? oldSize : size;
        if (getCapacity() < size)
        {
            int capacity2 = 2 * getCapacity();
            hkArrayUtil::_reserve(alloc, this, size < capacity2 ? capacity2 : size, sizeof(T));
        }
        hkArrayUtil::copy(m_data, a.m_data, copiedSize);
        hkArrayUtil::constructWithArray(m_data + copiedSize, size - copiedSize, a.m_data + copiedSize);
        m_size = size;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}

    unsigned int m_memSizeAndRefCount;
};

class hkbSequencedData : public hkReferencedObject
{
public:
    hkbSequencedData() {}
};

class hkbIntVariableSequencedData : public hkbSequencedData
{
public:
    struct Sample
    {
        float m_time;
        int m_value;
    };

    hkbIntVariableSequencedData(const hkbIntVariableSequencedData& data);

    hkArray<Sample> m_samples;  // +0x10
    int m_variableIndex;        // +0x20
};

// src: PC_PDB_2019 0x141a79280
hkbIntVariableSequencedData::hkbIntVariableSequencedData(const hkbIntVariableSequencedData& data)
    : m_variableIndex(data.m_variableIndex)
{
    m_samples = data.m_samples;
}
}   // namespace f4m_141a79280
