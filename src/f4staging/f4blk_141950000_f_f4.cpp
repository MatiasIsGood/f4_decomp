// src/f4staging/f4blk_141950000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14195f8e0
namespace f4m_14195f8e0 {
struct Elem32 {
    char pad[32];
};

struct BucketTable {
    hkArray<hkArray<Elem32>> m_buckets;
    int m_count;

    BucketTable(int numBuckets);
};

BucketTable::BucketTable(int numBuckets) : m_count(0) {
    m_buckets.clear();
    m_count = 0;
    m_buckets.setSize(numBuckets);
    for (int i = 0; i < numBuckets; ++i) {
        m_buckets[i].clear();
    }
}
}   // namespace f4m_14195f8e0
