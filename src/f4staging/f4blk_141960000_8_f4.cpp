// src/f4staging/f4blk_141960000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419685a0
namespace f4m_1419685a0 {
struct Elem32 {
    char pad[0x20];
};

struct BucketTable {
    hkArray<hkArray<Elem32> > m_buckets;
    int m_count;

    static void* operator new(hk_size_t sz) {
        return hkContainerHeapAllocator().get(0).blockAlloc((int)sz);
    }

    __forceinline BucketTable(int n) : m_count(0) {
        m_buckets.clear();
        m_count = 0;
        m_buckets.setSize(n);
        for (int i = 0; i < n; ++i) {
            m_buckets[i].clear();
        }
    }
};

struct Holder {
    BucketTable* m_table;
    void FUN_1419685a0();
};

void Holder::FUN_1419685a0() {
    m_table = new BucketTable(0x407);
}
}   // namespace f4m_1419685a0
