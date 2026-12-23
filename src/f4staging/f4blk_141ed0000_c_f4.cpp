// src/f4staging/f4blk_141ed0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x141edcde0
namespace f4m_141edcde0 {
class hkMemoryAllocator;

struct hkResult
{
    hkResult() {}

    int m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void GetClassType();
    virtual void GetContentStatistics();
    virtual void DeleteThis();
    union { volatile long referenceWord; struct { unsigned short count, allocationSize; }; };
    void RemoveReference() {
        if (!allocationSize) return;
        long before, after;
        do {
            before = referenceWord;
            after = (before & ~0xffff) | ((before - 1) & 0xffff);
        } while (_InterlockedCompareExchange(&referenceWord, after, before) != before);
        if (!(unsigned short)after) DeleteThis();
    }
};
class hkbFootIkModifier {
public:
    struct Leg {
        float kneeAxis[4], footEnd[4], ankleRotation[4];
        float heightsAndAngles[8];
        unsigned short boneIndices[4];
        hkReferencedObject* eventPayload;
        float runtimeData[12];
        Leg(const Leg&);
        Leg& operator=(const Leg&);
        ~Leg() { if (eventPayload) eventPayload->RemoveReference(); eventPayload = 0; }
    };
};

template <typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            const int cap2 = 2 * capacity;
            const int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray& operator=(const hkArray& a);
};

namespace hkArrayUtilHelpers
{
template <typename T>
inline void copy(T* dst, const T* src, int n)
{
    for (int i = 0; i < n; ++i)
    {
        dst[i] = src[i];
    }
}

template <typename T>
inline void constructWithArray(T* t, int n, const T* tcopy)
{
    for (int i = 0; i < n; ++i)
    {
        new (t + i) T(tcopy[i]);
    }
}
}

typedef hkArray<hkbFootIkModifier::Leg, hkContainerHeapAllocator> LegArray;

// src: PC_PDB_2019 0x141edcde0
template <>
LegArray& LegArray::operator=(const LegArray& a)
{
    const int newSize = a.getSize();
    const int copiedSize = (newSize > m_size) ? m_size : newSize;

    const int oldSize = m_size;
    _reserve(hkContainerHeapAllocator::get(), newSize);
    hkbFootIkModifier::Leg* removed = m_data + newSize;
    for (int i = oldSize - newSize - 1; i >= 0; --i)
        removed[i].~Leg();

    hkArrayUtilHelpers::copy(m_data, a.m_data, copiedSize);
    hkArrayUtilHelpers::constructWithArray(m_data + copiedSize, newSize - copiedSize, a.m_data + copiedSize);

    m_size = newSize;
    return *this;
}
}   // namespace f4m_141edcde0
