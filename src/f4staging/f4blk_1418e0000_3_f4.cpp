// src/f4staging/f4blk_1418e0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418e3ae0
namespace f4m_1418e3ae0 {
struct BucketSorter {
    const hkArray<int>* m_keys;
    int m_numKeys;

    hkResult sort(const hkArray<int>& counts, hkArray<int>& out);
};

hkResult BucketSorter::sort(const hkArray<int>& counts, hkArray<int>& out) {
    hkResult r1 = out.trySetSize(m_numKeys);
    if (r1 != HK_SUCCESS) {
        return HK_FAILURE;
    }
    int numBuckets = counts.getSize();
    if (numBuckets <= 0) {
        return HK_SUCCESS;
    }
    hkArray<int, hkContainerTempAllocator> offsets;
    hkResult r2 = offsets.trySetSize(numBuckets);
    if (r2 != HK_SUCCESS) {
        return HK_FAILURE;
    }
    int* offsetsPtr = offsets.begin();
    int sum = 0;
    for (int i = 0; i < numBuckets; ++i) {
        offsetsPtr[i] = sum;
        sum += counts[i];
    }
    const int* keys = m_keys->begin();
    int* dst = out.begin();
    for (int i = 0; i < m_numKeys; ++i) {
        int idx = offsetsPtr[keys[i]]++;
        dst[idx] = i;
    }
    return HK_SUCCESS;
}
}   // namespace f4m_1418e3ae0

// @f4 0x1418e3c60
namespace f4m_1418e3c60 {
struct BucketSorter {
    hkArray<int>* m_keys;
    int m_numKeys;

    void remapBuckets(const hkArray<int>& remap, int newNumBuckets, hkArray<int>& counts);
};

void BucketSorter::remapBuckets(const hkArray<int>& remap, int newNumBuckets, hkArray<int>& counts) {
    for (int i = 0; i < m_numKeys; ++i) {
        (*m_keys)[i] = remap[(*m_keys)[i]];
    }
    hkArray<int, hkContainerTempAllocator> newCounts(newNumBuckets, 0);
    for (int i = 0; i < counts.getSize(); ++i) {
        newCounts[remap[i]] += counts[i];
    }
    counts.setSize(newNumBuckets);
    for (int i = 0; i < newNumBuckets; ++i) {
        counts[i] = newCounts[i];
    }
}
}   // namespace f4m_1418e3c60
