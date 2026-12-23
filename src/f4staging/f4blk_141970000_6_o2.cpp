// src/f4staging/f4blk_141970000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141976720
namespace f4m_141976720 {
struct Elem40 {
    char pad[40];
};

struct BucketTable {
    hkArray<hkArray<Elem40>> m_buckets;
    int m_count;

    void FUN_141976720(int numBuckets);
};

void BucketTable::FUN_141976720(int numBuckets) {
    m_buckets.clear();
    m_count = 0;
    m_buckets.setSize(numBuckets);
    for (int i = 0; i < numBuckets; ++i) {
        m_buckets[i].clear();
    }
}
}   // namespace f4m_141976720

// @f4 0x1419768b0
namespace f4m_1419768b0 {
struct Elem16 {
    hkUint64 a;
    hkUint64 b;
};

struct BucketTable {
    hkArray<hkArray<Elem16>> m_buckets;
    int m_count;

    void reset(int numBuckets);
};

void BucketTable::reset(int numBuckets) {
    m_buckets.clear();
    m_count = 0;
    m_buckets.setSize(numBuckets);
    for (int i = 0; i < numBuckets; ++i) {
        m_buckets[i].clear();
    }
}
}   // namespace f4m_1419768b0
