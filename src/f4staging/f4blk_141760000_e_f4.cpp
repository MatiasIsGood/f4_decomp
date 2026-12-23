// src/f4staging/f4blk_141760000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14176e8f0
namespace f4m_14176e8f0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" hkMemoryAllocator DAT_14382a4d0;

static __forceinline hkMemoryAllocator& hkContainerHeapAllocator_get() {
    return DAT_14382a4d0;
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline ~hkArrayBase() {
        int cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & 0x80000000) == 0) {
            hkContainerHeapAllocator_get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int>(0x80000000);
    }
};

struct hknpBodyIdPair {
    uint32_t a;
    uint32_t b;
};

struct hkBlockStreamRange {
    uint8_t unk00[0x10];
};

template <typename T>
struct hknpGrid {
    hkArrayBase<T> m_cells;
};

struct hknpCollisionCacheStream {
    uint8_t unk00[0x20];
    hkArrayBase<void*> m_blocks;
    uint8_t unk30[0xd0];
};

class hknpCollisionCacheManager {
public:
    hknpCollisionCacheStream m_cacheStream;
    hknpCollisionCacheStream m_childCacheStream;
    hknpCollisionCacheStream m_mergeCacheStream;
    hknpCollisionCacheStream m_mergeChildCacheStream;
    hknpCollisionCacheStream m_newCacheStream;
    hknpCollisionCacheStream m_newChildCacheStream;
    hknpCollisionCacheStream m_inactiveCacheStream;
    hknpCollisionCacheStream m_inactiveChildCacheStream;
    hknpCollisionCacheStream m_newUserCacheStream;
    hknpCollisionCacheStream m_newUserChildCacheStream;
    hknpCollisionCacheStream m_crossGridCacheStream;
    hknpCollisionCacheStream m_crossGridChildCacheStream;
    hkArrayBase<hknpBodyIdPair> m_forcedNewBodyPairs;
    hknpGrid<hkBlockStreamRange> m_cacheGrid;
    hknpGrid<hkBlockStreamRange> m_mergeCacheGrid;
    hknpGrid<hkBlockStreamRange> m_inactiveCacheGrid;

    ~hknpCollisionCacheManager();
};

// src: PC_PDB_2019 0x14176e8f0
hknpCollisionCacheManager::~hknpCollisionCacheManager() {}
}   // namespace f4m_14176e8f0
