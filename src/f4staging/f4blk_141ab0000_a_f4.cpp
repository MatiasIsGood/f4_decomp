// src/f4staging/f4blk_141ab0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141aba650
namespace f4m_141aba650 {
class hkMemoryAllocator;

class hkBaseObject
{
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject
{
public:
    hkReferencedObject() : memSizeAndRefCount(0xffff0001) {}
    virtual ~hkReferencedObject();

    uint32_t memSizeAndRefCount;
};

template <typename T>
class hkArray
{
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename K, typename V>
class hkPointerMap
{
public:
    hkPointerMap() : m_elem(0), m_numElems(0), m_hashMod(-1) {}

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

class hkMemorySnapshot
{
public:
    hkMemorySnapshot(hkMemoryAllocator* allocator);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

class hkFreeList
{
public:
    hkFreeList(uint64_t elementSize, uint64_t alignment, uint64_t blockSize, hkMemoryAllocator* elementAllocator, hkMemoryAllocator* blockAllocator);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
};

class hkTrackerLayoutCalculator;

class hkTrackerScanSnapshot : public hkReferencedObject
{
public:
    struct Block
    {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
    };

    hkTrackerScanSnapshot();
    virtual ~hkTrackerScanSnapshot();

    hkArray<Block*> m_blocks;
    hkPointerMap<const void*, Block*> m_blockMap;
    hkMemorySnapshot m_rawSnapshot;
    hkArray<char> m_memSysStatistics;
    hkFreeList m_blockFreeList;
    hkTrackerLayoutCalculator* m_layoutCalc;
    hkPointerMap<uint64_t, int> m_traceMap;
    hkArray<char> m_traceText;
    hkArray<Block*> m_references;
    hkArray<uint64_t> m_callStackIds;
};

// src: PC_PDB_2019 0x141aba650
hkTrackerScanSnapshot::hkTrackerScanSnapshot()
    : m_rawSnapshot(0),
      m_blockFreeList(sizeof(Block), sizeof(void*), 4096, 0, 0),
      m_layoutCalc(0)
{
}
}   // namespace f4m_141aba650
