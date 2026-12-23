// src/f4staging/f4blk_141f60000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141f6f1c0
namespace f4m_141f6f1c0 {
// Havok's allocator interface.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
};

// The success flag of a Havok operation.
struct hkResult {
    hkResult() {}

    int m_enum;
};

namespace hkTrait {
template <int B>
struct TraitBool {};
}

class hkArrayUtil {
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

    template <class T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    template <class T>
    static void constructWithArray(T* dst, int n, const T* src)
    {
        for (int i = 0; i < n; ++i)
            ::new ((void*)(dst + i)) T(src[i]);
    }
};

// One bone's settings in a look-at modifier (0x210 bytes).
struct BSLookAtModifierBoneData {
    BSLookAtModifierBoneData(const BSLookAtModifierBoneData& other);
    BSLookAtModifierBoneData& operator=(const BSLookAtModifierBoneData& other);

    uint8_t data[0x210];
};

template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n) {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<0>);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
hkArrayBase<T>& hkArrayBase<T>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase<T>& a, hkTrait::TraitBool<0>)
{
    const int newSize = a.m_size;
    const int copiedSize = newSize > m_size ? m_size : newSize;

    reserve(alloc, newSize);
    hkArrayUtil::copy(m_data, a.m_data, copiedSize);
    hkArrayUtil::constructWithArray(m_data + copiedSize, newSize - copiedSize, a.m_data + copiedSize);

    m_size = newSize;
    return *this;
}

// src: PC_PDB_2019 0x141f6f1c0
template hkArrayBase<BSLookAtModifierBoneData>& hkArrayBase<BSLookAtModifierBoneData>::copyFromArray(hkMemoryAllocator&, const hkArrayBase<BSLookAtModifierBoneData>&, hkTrait::TraitBool<0>);
}   // namespace f4m_141f6f1c0
