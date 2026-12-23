// src/f4staging/f4blk_1428e0000_c_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>

// @f4 0x1428ec390
namespace f4m_1428ec390 {
// src: reasoned from the indexed 9-dword table and six sentinel tests in the target.
typedef struct {
    char pad00[0x38];
    unsigned int entryOffset;
} Owner;
typedef struct { unsigned int a[9]; } E;
extern "C" unsigned int FUN_1428ec390(Owner* self, int index) {
    unsigned int* base = (unsigned int*)((char*)self + self->entryOffset);
    E ev;
    memcpy(&ev, base + (size_t)index*9, sizeof(ev));
    unsigned int* e = ev.a;
    unsigned int r = 0;
    r |= ((int)((e[6] >> 16) - 1) >> 31) & 1;
    r |= ((int)((e[7] >> 16) - 1) >> 31) & 0x10;
    r |= ((int)(0xfffeu - (e[8] >> 16)) >> 31) & 8;
    r |= ((int)(0xfffeu - (unsigned short)e[7]) >> 31) & 2;
    r |= ((int)(0xfffeu - (unsigned short)e[8]) >> 31) & 0x20;
    r |= ((int)((unsigned short)e[6] - 1) >> 31) & 4;
    return r;
}
}   // namespace f4m_1428ec390

// @f4 0x1428ec810
namespace f4m_1428ec810 {
extern "C" const unsigned int DAT_1430a0918;

namespace Umbra {

typedef unsigned int UINT32;

class Vector3 {
public:
    enum Empty { NO_INIT };
    float x, y, z;
    explicit Vector3(Empty) {}
    Vector3(void) : x(0.0f), y(0.0f), z(0.0f) {}
    Vector3(const Vector3& s) { x = s.x; y = s.y; z = s.z; }
    Vector3(float cx, float cy, float cz) : x(cx), y(cy), z(cz) {}
    const float& operator[](int i) const { return (&x)[i]; }
    float& operator[](int i) { return (&x)[i]; }
};

class AABB {
private:
    Vector3 m_min;
    Vector3 m_max;
public:
    enum Empty { NO_INIT };
    AABB(Empty) : m_min(Vector3::NO_INIT), m_max(Vector3::NO_INIT) {}
    AABB(void) : m_min(FLT_MAX,FLT_MAX,FLT_MAX), m_max(-FLT_MAX,-FLT_MAX,-FLT_MAX) {}
    AABB(const AABB& s) : m_min(s.m_min), m_max(s.m_max) {}
    AABB(const Vector3& mn, const Vector3& mx) { set(mn, mx); }
    AABB& operator=(const AABB& s) { m_min = s.m_min; m_max = s.m_max; return *this; }
    void set(const Vector3& mn, const Vector3& mx) { m_min = mn; m_max = mx; }
    const Vector3& getMin(void) const { return m_min; }
    const Vector3& getMax(void) const { return m_max; }
};

class DataPtr {
public:
    DataPtr(void) : m_offset(0) {}
    DataPtr(UINT32 ofs) : m_offset(ofs) {}
    bool operator!(void) const { return m_offset == 0; }
    UINT32 getOffset(void) const { return m_offset; }
    void* getAddr(void* base) const { return !m_offset ? 0 : (unsigned char*)base + m_offset; }
    const void* getAddr(const void* base) const { return !m_offset ? 0 : (const unsigned char*)base + m_offset; }
    const void* getAddrNoCheck(const void* base) const { return (const unsigned char*)base + m_offset; }
private:
    UINT32 m_offset;
};

class DataArray {
public:
    DataArray(void) : m_base(0), m_ofs(), m_elemSize(0), m_count(0) {}
    DataArray(const void* base, DataPtr ofs, int elemSize, int count)
        : m_base(base), m_ofs(ofs), m_elemSize(elemSize), m_count(count) {}
    bool operator!(void) const { return !m_ofs; }
    int getCount(void) const { return m_count; }
    const void* m_base;
    DataPtr     m_ofs;
    int         m_elemSize;
    int         m_count;
};

class BitDataArray {
public:
    BitDataArray(void) : m_array(), m_bitOffset(0) {}
    BitDataArray(const DataArray& arr, int bitOffset, int bitLen = -1)
        : m_array(arr), m_bitOffset(bitOffset), m_bitLen(bitLen) {}
    bool operator!(void) const { return !m_array; }
    DataArray m_array;
    UINT32    m_bitOffset;
    int       m_bitLen;
};

class KDTree {
public:
    KDTree(int nodes, const UINT32* data, const DataArray& splitValues)
        : m_numNodes(nodes), m_data(data),
          m_lut(m_data + getNodeArraySize(nodes)), m_splitValues(splitValues) {}
    KDTree(void) : m_numNodes(0), m_data(0) {}
    static int getDataDwords(int numNodes)
    {
        return getNodeArraySize(numNodes) + (getLUTSize(numNodes) >> 2);
    }
    static int getLUTSize(int numNodes);
    static UINT32 getNodeArraySize(int numNodes)
    {
        return (UINT32)((numNodes * 2 + 31) >> 5);
    }
private:
    UINT32          m_numNodes;
    const UINT32*   m_data;
    const UINT32*   m_lut;
    DataArray       m_splitValues;
};

struct SerializedTreeData {
    UINT32      m_nodeCount_mapWidth;
    DataPtr     m_treeData;
    DataPtr     m_map;
    UINT32      m_numSplitValues;
    DataPtr     m_splitValues;

    int getNodeCount(void) const { return m_nodeCount_mapWidth >> 5; }
    int getMapWidth(void) const { return m_nodeCount_mapWidth & 0x1F; }
    DataArray getTreeData(const void* base) const
    {
        return DataArray(base, m_treeData, sizeof(UINT32), KDTree::getDataDwords(getNodeCount()));
    }
    DataArray getSplitValues(const void* base) const
    {
        return DataArray(base, m_splitValues, sizeof(float), m_numSplitValues);
    }
};

class ImpTome {
public:
    const Vector3& getTreeMin(void) const { return m_treeMin; }
    const Vector3& getTreeMax(void) const { return m_treeMax; }
    const SerializedTreeData& getTileTree(void) const { return m_tileTree; }
    void* getBase(void) const { return (void*)this; }

private:
    UINT32              m_versionMagic;
    UINT32              m_crc32;
    UINT32              m_size;
    float               m_lodBaseDistance;
    UINT32              m_flags;
    Vector3             m_treeMin;
    Vector3             m_treeMax;
    SerializedTreeData  m_tileTree;
};

struct GeneratorTree {
    KDTree          tree;
    BitDataArray    map;
    int             mapWidth;
    AABB            aabb;
};

class Allocator;
template<class T> class Array {
public:
    Allocator* allocator;
    T* data;
    int capacity;
    int size;
    int getSize() const { return size; }
};

class RuntimeTomeGenerator {
public:
    AABB& getAABBByIndex(AABB& bounds, int index);

private:
    struct Estimate { int numTargets; int numMaxCells; int numGates; int numMaxClusters; };
    struct GeneratorTile { int x; };
    struct EmptyTile { AABB m_aabb; int m_slot; };
    struct ExternalPortal { int x; };
    typedef Array<GeneratorTile> TileArray;

    GeneratorTree getInputTree(int index);
    bool isEmpty(int inputIndex) { return inputIndex >= m_tiles.getSize(); }

    Allocator* m_mainAllocator;
    Allocator* m_resultAllocator;
    Estimate m_estimate;
    KDTree m_topLevelTree;
    UINT32 m_flags;
    const ImpTome** m_tomes;
    int m_numTomes;
    TileArray m_tiles;
    AABB m_minBounds;
    AABB m_bounds;
    Array<int> m_leafStarts;
    Array<int> m_slotToIndex;
    Array<EmptyTile> m_emptyTiles;
    Array<DataPtr> m_emptySlotOfs;
    int m_numSlots;
    bool m_missingMatchingData;
    KDTree m_defaultTree;
};

static inline const void* map(const DataArray& arr)
{
    return arr.m_ofs.getAddr(arr.m_base);
}

// src: reasoned from Umbra 3 SDK source RuntimeTomeGenerator::getInputTree, auroramod/x64-zt deps/umbra3
GeneratorTree RuntimeTomeGenerator::getInputTree(int index)
{
    if (isEmpty(index))
    {
        GeneratorTree tree;
        tree.tree = m_defaultTree;
        tree.map = BitDataArray(DataArray(((const UINT32*)&DAT_1430a0918) - 1, DataPtr((UINT32)sizeof(UINT32)), sizeof(UINT32), -1), 0);
        tree.mapWidth = 1;
        AABB bounds(AABB::NO_INIT);
        tree.aabb = getAABBByIndex(bounds, index);
        return tree;
    }

    const ImpTome* input = m_tomes[index];
    SerializedTreeData serialized = input->getTileTree();

    GeneratorTree tree;

    tree.tree = KDTree(
        serialized.getNodeCount(),
        (const UINT32*)map(serialized.getTreeData(input)),
        DataArray((const float*)map(serialized.getSplitValues(input)) - 1, DataPtr(4), sizeof(float), serialized.m_numSplitValues));

    tree.map = BitDataArray();
    tree.mapWidth = 0;
    tree.aabb = AABB(input->getTreeMin(), input->getTreeMax());

    return tree;
}

}
}   // namespace f4m_1428ec810
