// src/f4staging/f4blk_141f30000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141f31780
namespace f4m_141f31780 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);

    template <class T>
    T* _bufAlloc(int& reqNumInOut) {
        int n = reqNumInOut * static_cast<int>(sizeof(T));
        void* p = bufAlloc(n);
        reqNumInOut = n / static_cast<int>(sizeof(T));
        return static_cast<T*>(p);
    }
};

struct hkContainerHeapAllocator {
    struct Allocator : public hkMemoryAllocator {};

    static hkMemoryAllocator& get();
};

// hkContainerHeapAllocator::s_alloc (RTTI: hkContainerHeapAllocator::Allocator).
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

inline hkMemoryAllocator& hkContainerHeapAllocator::get() { return DAT_14382a4d0; }

namespace hkcdPlanarGeometryPrimitives {
struct PlaneIdDiscriminant {};
} // namespace hkcdPlanarGeometryPrimitives

template <class T, T INVALID, class Discriminant>
struct hkHandle {
    T m_value;
};

namespace hkTrait {
template <int V>
struct TraitBool {};
} // namespace hkTrait

template <class T, class Allocator>
class hkArray {
public:
    enum {
        DONT_DEALLOCATE_FLAG = 0x80000000,
    };

    hkArray(const hkArray& a) : m_data(nullptr), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {
        int capacity = a.m_size;
        const int n = capacity;
        T* p = n ? Allocator::get()._bufAlloc<T>(capacity) : nullptr;
        m_data = p;
        m_size = n;
        m_capacityAndFlags = capacity ? capacity : DONT_DEALLOCATE_FLAG;
        copy(p, a.m_data, n);
    }

    static void copy(T* dst, const T* src, int n) {
        for (int i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkArrayUtil {
public:
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TraitBool<0>);
};

typedef hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;
typedef hkArray<PlaneId, hkContainerHeapAllocator> PlaneIdArray;

// src: PC_PDB_2019 0x141f31780
template <>
void hkArrayUtil::constructWithCopy<PlaneIdArray>(PlaneIdArray* t, int n, const PlaneIdArray& tcopy,
                                                  hkTrait::TraitBool<0>) {
    for (int i = 0; i < n; ++i) {
        new (t + i) PlaneIdArray(tcopy);
    }
}
}   // namespace f4m_141f31780
