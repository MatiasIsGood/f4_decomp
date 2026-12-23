// src: PC_PDB_2019 0x1418f15b0
#include "f4_common.h"
#include "hkPlanarPrelude.h"

extern "C" hkContainerHeapAllocator::Allocator DAT_14382a4d0;

struct HeapAlloc14382a4d0 {
    __forceinline hkMemoryAllocator& get(void*) const { return DAT_14382a4d0; }
};

typedef hkArray<int, HeapAlloc14382a4d0> IntHeapArray;

template <>
class hkArrayBase<IntHeapArray> {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = int(0x80000000)
    };
    IntHeapArray* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline static void __cdecl copy(IntHeapArray* dst, const IntHeapArray* src, int n) {
        for (int i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    hkArrayBase<IntHeapArray>& copyFromArray(
        hkMemoryAllocator& alloc,
        const hkArrayBase<IntHeapArray>& a,
        hkTrait::TypeIsClass);
};

hkArrayBase<IntHeapArray>& hkArrayBase<IntHeapArray>::copyFromArray(
    hkMemoryAllocator& alloc,
    const hkArrayBase<IntHeapArray>& a,
    hkTrait::TypeIsClass) {
    int oldSize = m_size;
    int newSize = a.m_size;
    int copiedSize = newSize > oldSize ? oldSize : newSize;
    int cap = m_capacityAndFlags & CAPACITY_MASK;
    if (cap < newSize) {
        int cap2 = 2 * cap;
        int newCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(alloc, this, newCap, sizeof(IntHeapArray));
    }
    hkArrayUtil::destruct(m_data + newSize, oldSize - newSize, hkTrait::TypeIsClass());
    copy(m_data, a.m_data, copiedSize);
    hkArrayUtil::constructWithArray(
        m_data + copiedSize, newSize - copiedSize, a.m_data + copiedSize, hkTrait::TypeIsClass());
    m_size = newSize;
    return *this;
}
