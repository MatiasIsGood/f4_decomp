// src/f4staging/f4blk_1428e0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1428ed140
namespace f4m_1428ed140 {
namespace Umbra
{

struct RelativeOffset
{
    uint32_t m_offset;

    const void* resolve(const void* base) const
    {
        return (m_offset == 0) ? 0 : (reinterpret_cast<const uint8_t*>(base) + m_offset);
    }
};

struct CellBitTable
{
    uint32_t m_unk00;
    RelativeOffset m_dataOffset;
    uint32_t m_bitWidth;
    uint32_t m_stride;
};

class ImpTome
{
public:
    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    uint32_t m_unk28;
    uint32_t m_treeNodeCount;
    RelativeOffset m_treeDataOffset;
    uint32_t m_unk34;
    uint32_t m_unk38;
    uint32_t m_nodeDataOffset;
    uint32_t m_unk40;
    uint32_t m_unk44;
    uint64_t m_unk48;
    uint64_t m_unk50;
    uint64_t m_unk58;
    uint64_t m_unk60;
    uint64_t m_unk68;
    uint64_t m_unk70;
    uint64_t m_unk78;
    uint64_t m_unk80;
    uint64_t m_unk88;
    uint64_t m_unk90;
    uint64_t m_unk98;
    uint32_t m_unkA0;
    RelativeOffset m_cellTableOffset;
};

struct DataArray
{
    struct OffsetStride
    {
        uint32_t m_offset;
        uint32_t m_elemSize;
    };

    struct CountPad
    {
        uint32_t m_count;
        uint32_t m_pad;
    };

    const void* m_base;
    OffsetStride m_desc;
    CountPad m_size;
};

class KDTree
{
public:
    static int getLUTSize(int count);
    int FUN_1428e3630(int nodeIndex);

    uint32_t m_numNodes;
    uint32_t m_pad;
    const uint32_t* m_nodes;
    const uint32_t* m_lut;
    DataArray m_nodeData;
};

struct CellRecord
{
    uint64_t m_unk00;
    int32_t m_tileId;
    int32_t m_nodeIndex;
    uint64_t m_unk10;
    int32_t m_externalTileId;
    uint32_t m_unk1C;
    uint64_t m_unk20;
    uint64_t m_unk28;
};

struct GeneratorTile
{
    int32_t m_tomeIndex;
    uint32_t m_unk04;
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
};

class RuntimeTomeGenerator
{
public:
    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint64_t m_unk30;
    uint64_t m_unk38;
    uint64_t m_unk40;
    uint64_t m_unk48;
    uint64_t m_unk50;
    const ImpTome** m_tomes;
    uint64_t m_unk60;
    uint64_t m_recordsAlloc;
    CellRecord* m_records;
    int32_t m_recordsCapacity;
    int32_t m_recordsCount;
    uint64_t m_unk80;
    uint64_t m_unk88;
    uint64_t m_unk90;
    uint64_t m_unk98;
    uint64_t m_unkA0;
    uint64_t m_unkA8;
    uint64_t m_unkB0;
    uint64_t m_unkB8;
    uint64_t m_unkC0;
    uint64_t m_unkC8;
    uint64_t m_unkD0;
    uint64_t m_unkD8;
    uint64_t m_externalRecordsAlloc;
    CellRecord* m_externalRecords;
    uint64_t m_unkF0;
    uint64_t m_unkF8;
    uint64_t m_unk100;
    uint64_t m_unk108;
    uint64_t m_unk110;
    uint64_t m_unk118;
    uint64_t m_unk120;
    uint64_t m_unk128;
    uint64_t m_unk130;
    uint64_t m_unk138;
    uint64_t m_unk140;
    uint64_t m_unk148;
    uint64_t m_unk150;
    uint64_t m_unk158;
    uint64_t m_unk160;
    uint64_t m_unk168;
    uint64_t m_unk170;
    uint64_t m_unk178;
    uint64_t m_unk180;
    uint64_t m_unk188;
    uint64_t m_unk190;
    uint64_t m_unk198;
    uint64_t m_unk1A0;
    uint64_t m_unk1A8;
    uint64_t m_unk1B0;
    uint64_t m_unk1B8;
    uint64_t m_unk1C0;
    uint64_t m_unk1C8;
    uint64_t m_unk1D0;
    uint64_t m_unk1D8;
    uint64_t m_unk1E0;
    uint64_t m_unk1E8;
    uint64_t m_unk1F0;
    uint64_t m_unk1F8;
    uint64_t m_unk200;
    uint64_t m_unk208;
    uint64_t m_unk210;
    uint64_t m_unk218;
    uint64_t m_unk220;
    uint64_t m_unk228;
    uint64_t m_unk230;
    uint64_t m_unk238;
    uint64_t m_unk240;
    uint64_t m_unk248;
    uint64_t m_unk250;
    uint64_t m_unk258;
    GeneratorTile* m_generatorTiles;

    int getCellBitEntry(int index, int scale, int bias); // src: reasoned (Umbra::RuntimeTomeGenerator member; sibling of getAABBByIndex 0x1428ec220 sharing +0x70/+0x7c/+0xe8 arrays; called by 0x1428e8010 and 0x1428e9380)
};

static inline uint32_t readBits32(const uint32_t* bits, int32_t packed)
{
    uint32_t bitPos = static_cast<uint32_t>(packed) << 5;
    uint32_t wordIndex = static_cast<uint32_t>(static_cast<int32_t>(bitPos) >> 5);
    uint32_t bitOffset = bitPos & 31;
    uint32_t highShift = 32 - bitOffset;
    uint32_t lowData = bits[wordIndex];
    uint32_t keepHigh = ~((1u << highShift) - 1);
    uint32_t highData = bits[wordIndex + 1] << highShift;
    uint32_t useHigh = static_cast<uint32_t>((-static_cast<int32_t>(bitOffset)) >> 31);
    return (highData & keepHigh & useHigh) | (lowData >> bitOffset);
}

static inline uint32_t readBitsN(const uint32_t* bits, int32_t packed, uint32_t width)
{
    uint32_t bitPos = static_cast<uint32_t>(packed * static_cast<int32_t>(width));
    uint32_t wordIndex = static_cast<uint32_t>(static_cast<int32_t>(bitPos) >> 5);
    uint32_t bitOffset = bitPos & 31;
    uint32_t highShift = 32 - bitOffset;
    uint32_t lowData = bits[wordIndex];
    uint32_t highData = bits[wordIndex + 1] << highShift;
    uint32_t keepHigh = ~((1u << (31 - bitOffset)) - 1);
    uint32_t widthMask = (1u << width) - 1;
    return ((highData & keepHigh) | (lowData >> bitOffset)) & widthMask;
}

int RuntimeTomeGenerator::getCellBitEntry(int index, int scale, int bias)
{
    int64_t idx = index;
    int64_t count = m_recordsCount;
    int32_t tileId;
    if (index >= m_recordsCount)
        tileId = m_externalRecords[idx - count].m_externalTileId;
    else
        tileId = m_records[idx].m_tileId;

    DataArray nodeData;
    nodeData.m_desc.m_elemSize = 4;
    const ImpTome* tome = m_tomes[m_generatorTiles[tileId].m_tomeIndex];
    nodeData.m_desc.m_offset = tome->m_nodeDataOffset;
    nodeData.m_size.m_count = tome->m_treeNodeCount >> 5;
    KDTree::getLUTSize(static_cast<int>(nodeData.m_size.m_count));

    RelativeOffset treeOff = tome->m_treeDataOffset;
    const uint32_t* treeNodes = reinterpret_cast<const uint32_t*>(treeOff.resolve(tome));
    uint32_t numNodes = tome->m_treeNodeCount >> 5;

    KDTree tree;
    tree.m_nodes = treeNodes;
    tree.m_nodeData.m_base = tome;
    tree.m_numNodes = numNodes;
    tree.m_lut = treeNodes + static_cast<uint32_t>((static_cast<int32_t>(numNodes) * 2 + 31) >> 5);
    tree.m_nodeData.m_desc = nodeData.m_desc; // Q14: copy 8-byte {offset, elemSize} and {count, pad} halves as qwords
    tree.m_nodeData.m_size = nodeData.m_size;

    int32_t nodeIndex = m_records[idx].m_nodeIndex;
    int32_t cellIndex = nodeIndex - tree.FUN_1428e3630(nodeIndex);

    RelativeOffset cellTableOff = tome->m_cellTableOffset;
    const CellBitTable* table = reinterpret_cast<const CellBitTable*>(cellTableOff.resolve(tome));
    const CellBitTable* entry = &table[cellIndex];
    uint32_t width = entry->m_bitWidth;
    uint32_t stride = entry->m_stride;
    if (width == 0)
        return 0;

    RelativeOffset dataOff = entry->m_dataOffset;
    const uint32_t* bits = reinterpret_cast<const uint32_t*>(dataOff.resolve(tome));
    int32_t packed = static_cast<int32_t>(stride) * scale + bias;

    if (width == 32)
        return static_cast<int>(readBits32(bits, packed));
    return static_cast<int>(readBitsN(bits, packed, width));
}

}
}   // namespace f4m_1428ed140

// @f4 0x1428ed3c0
namespace f4m_1428ed3c0 {
namespace Umbra
{
    class KDTree
    {
    public:
        static int getLUTSize(int numNodes);
    };
}

struct Node_1428ed3c0
{
    uint32_t data;
    uint32_t pad;
};

struct Tree_1428ed3c0
{
    char pad00[0x10];
    const uint32_t* pRoot;
    char pad18[0x10];
    const Node_1428ed3c0* pNodes;

    void FUN_1428ed610(int idx, int* pNumNodes, int* pNumLeaves) const;
    void FUN_1428ed3c0(size_t* pLutBytes, size_t* pNodeBytes) const;
};

// src: PC_PDB_2019 0x1428ed3c0
void Tree_1428ed3c0::FUN_1428ed3c0(size_t* pLutBytes, size_t* pNodeBytes) const
{
    int numNodes = 0;
    int numLeaves = 0;
    switch (*pRoot & 3)
    {
    case 0:
        numLeaves = 1;
        numNodes = 1;
        FUN_1428ed610(1, &numNodes, &numLeaves);
        FUN_1428ed610((pNodes[(int)(*pRoot >> 2)].data >> 2) + 1, &numNodes, &numLeaves);
        break;
    case 1:
        numNodes = 1;
        FUN_1428ed610(1, &numNodes, &numLeaves);
        FUN_1428ed610((*pRoot >> 4) + 1, &numNodes, &numLeaves);
        break;
    case 2:
        numNodes = 1;
        break;
    }
    const int n = numNodes;
    *pLutBytes = ((Umbra::KDTree::getLUTSize(n) >> 2) + ((n * 2 + 31) >> 5)) * sizeof(uint32_t);
    *pNodeBytes = (size_t)numNodes * sizeof(uint32_t);
}
}   // namespace f4m_1428ed3c0

// @f4 0x1428ed5a0
namespace f4m_1428ed5a0 {
// Recursive size count over a packed tree: the low two bits of a node's header (8-byte nodes at +0x10) select its
// kind. Kind 0 skips the number of nodes stored in the extended entry (8-byte entries at +0x28, indexed by
// header >> 2, count in bits 2 and up), kind 1 skips header >> 4 nodes, kind 2 counts as 1 and kind 3 as 0. Real
// names unknown.

struct Node1428ed5a0
{
    uint32_t header;   // 00
    uint32_t unk04;    // 04
};

struct Tree1428ed5a0
{
    int32_t CountFrom(int32_t index) const;

    char unk00[0x10];
    Node1428ed5a0* nodes;      // 10
    char unk18[0x28 - 0x18];
    Node1428ed5a0* extended;   // 28
};

int32_t Tree1428ed5a0::CountFrom(int32_t index) const
{
    uint32_t header = nodes[index].header;
    switch ((int32_t)(header & 3)) {
    case 0:
        header = extended[(int32_t)(header >> 2)].header >> 2;
        return CountFrom(index + 1 + header) + 1 + header;
    case 1:
        header >>= 4;
        return CountFrom(index + 1 + header) + 1 + header;
    case 2:
        return 1;
    default:
        return 0;
    }
}
}   // namespace f4m_1428ed5a0

// @f4 0x1428ed610
namespace f4m_1428ed610 {
struct TreeNodeWord {
    unsigned int bits;
    unsigned int extra;
};

struct TreeTable {
    char header[0x10];  // not yet named
    TreeNodeWord* nodes;
    char unknown[0x10];
    TreeNodeWord* links;
};

// Counts entries of a packed node stream, recursing into nested groups.
// src: reasoned name
void FUN_1428ed610(TreeTable* table, int index, int* outA, int* outB)
{
    int kind;
    for (;;) {
        kind = table->nodes[index].bits & 3;
        switch (kind) {
        case 0:
            ++*outB;
            ++*outA;
            FUN_1428ed610(table, index + 1, outA, outB);
            {
 int link = table->nodes[index].bits >> 2;
 index += (table->links[link].bits >> 2) + 1;
 }
            break;
        case 1:
            ++*outA;
            FUN_1428ed610(table, index + 1, outA, outB);
            index += 1 + (table->nodes[index].bits >> 4);
            break;
        case 2:
            ++*outA;
            return;
        default:
            return;
        }
    }
}
}   // namespace f4m_1428ed610

// @f4 0x1428ed750
namespace f4m_1428ed750 {
int FUN_1428e28f0(int count);

struct Desc1428ed750 {
    Desc1428ed750(struct Unk1428ed750* owner_, uint32_t value_, uint32_t kind_, int32_t size_) : owner(owner_), value(value_), kind(kind_), size(size_) {}
    struct Unk1428ed750* owner;
    uint32_t value;
    uint32_t kind;
    int32_t size;
};

struct Unk1428ed750 {
    Desc1428ed750 FUN_1428ed750();
    char pad0[0x2c];
    uint32_t bitCount;
    uint32_t value;
};

Desc1428ed750 Unk1428ed750::FUN_1428ed750() {
    int count = bitCount >> 5;
    return Desc1428ed750(this, value, 4, ((count * 2 + 31) >> 5) + (FUN_1428e28f0(count) >> 2));
}
}   // namespace f4m_1428ed750

// @f4 0x1428ed7b0
namespace f4m_1428ed7b0 {
namespace Umbra
{
int FUN_1428e28f0(int numNodes);

class DataPtr
{
 public:
    unsigned int m_offset;
};

class DataArray
{
 public:
    DataArray(const void* base, DataPtr ptr, int elemSize, int count)
        : m_base(base), m_ptr(ptr), m_elemSize(elemSize), m_count(count)
    {
    }

    const void* m_base;
    DataPtr m_ptr;
    int m_elemSize;
    int m_count;
};

class SerializedTreeData
{
 public:
    DataArray getTreeData(const void* base) const;

    int getTreeDataDwords() const
    {
        int numNodes = m_numNodes;
        return ((numNodes * 2 + 31) >> 5) + (FUN_1428e28f0(numNodes) >> 2);
    }

 private:
    unsigned int m_nodeWidth : 5;
    unsigned int m_numNodes : 27;
    DataPtr m_data;
};

// src: PDB 1.10.155 0x1428ed7b0 (Umbra::SerializedTreeData::getTreeData)
DataArray SerializedTreeData::getTreeData(const void* base) const
{
    return DataArray(base, m_data, 4, getTreeDataDwords());
}
}
}   // namespace f4m_1428ed7b0

// @f4 0x1428ed9f0
namespace f4m_1428ed9f0 {
uint64_t FUN_1428e39d0();
void FUN_1428f32c0(uint64_t, uint64_t);

void FUN_1428ed9f0(int64_t *argument1,int64_t argument2)



{

  int64_t value1;

  

  *argument1 = argument2;

  argument1[0x12] = argument2;

  if (argument2 == 0) {

    value1 = FUN_1428e39d0();

    argument1[0x12] = value1;

  }

  FUN_1428f32c0((uint64_t)(argument1 + 0x12),(uint64_t)(0x10));

  FUN_1428f32c0((uint64_t)(argument1 + 0x12),(uint64_t)(0));

  argument1[1] = 0;

  *(uint32_t *)(argument1 + 0x11) = 0;

  *(uint16_t *)((int64_t)argument1 + 0x8c) = 0;

  return;

}
}   // namespace f4m_1428ed9f0

// @f4 0x1428eda80
namespace f4m_1428eda80 {
// One slot of the map: the next slot in its bucket (or the free list), the key and the value.
struct UInt32MapEntry {
    int32_t next;
    uint32_t key;
    uint32_t value;
};

// A hash map from 32-bit keys to 32-bit values with chained slots and a free list.
struct UInt32Map {
    uint32_t* FUN_1428eda80(const uint32_t& key, const uint32_t& value);

    void* unk00;
    int32_t* buckets;
    UInt32MapEntry* entries;
    int32_t freeEntry;
    uint32_t bucketCount;
    uint32_t count;
};

bool FUN_1428f25e0(UInt32Map* map, bool force);

// Inserts key with value; returns the stored value, or null when the map cannot grow.
uint32_t* UInt32Map::FUN_1428eda80(const uint32_t& key, const uint32_t& value) {
    if (freeEntry == -1 && !FUN_1428f25e0(this, false)) {
        return nullptr;
    }
    int32_t index = freeEntry;
    freeEntry = entries[freeEntry].next;
    uint32_t bucket = (key + (key >> 10) + (key >> 20) + (key >> 5)) & (bucketCount - 1);
    entries[index].key = key;
    entries[index].value = value;
    entries[index].next = buckets[bucket];
    buckets[bucket] = index;
    ++count;
    return &entries[index].value;
}
}   // namespace f4m_1428eda80

// @f4 0x1428edb50
namespace f4m_1428edb50 {
// One slot of the map: the next slot in its bucket (or the free list), the key and the value.
struct UInt32MapEntry {
    int32_t next;
    uint32_t key;
    uint32_t value;
};

// A hash map from 32-bit keys to 32-bit values with chained slots and a free list.
struct UInt32Map {
    uint32_t* FUN_1428edb50(const uint32_t& key, const uint32_t& value);

    void* unk00;
    int32_t* buckets;
    UInt32MapEntry* entries;
    int32_t freeEntry;
    uint32_t bucketCount;
    uint32_t count;
};

bool FUN_1428f28c0(UInt32Map* map, bool force);

// Inserts key with value; returns the stored value, or null when the map cannot grow.
uint32_t* UInt32Map::FUN_1428edb50(const uint32_t& key, const uint32_t& value) {
    if (freeEntry == -1 && !FUN_1428f28c0(this, false)) {
        return nullptr;
    }
    int32_t index = freeEntry;
    freeEntry = entries[freeEntry].next;
    uint32_t bucket = (key + (key >> 10) + (key >> 20) + (key >> 5)) & (bucketCount - 1);
    entries[index].key = key;
    entries[index].value = value;
    entries[index].next = buckets[bucket];
    buckets[bucket] = index;
    ++count;
    return &entries[index].value;
}
}   // namespace f4m_1428edb50

// @f4 0x1428edd00
namespace f4m_1428edd00 {
// One classified element: the per-component lower and upper bounds.  src: reasoned name
struct FloatElement
{
    uint8_t m_unknown00[0x14];
    float m_fMin[3];    // +0x14
    float m_fMax[3];    // +0x20
};

// The object that owns the element table.  src: reasoned name
struct FloatTable
{
    uint8_t m_unknown00[0x58];
    FloatElement** m_ppElements;    // +0x58
};

// Checks how one value compares against the bounds of the listed elements: every
// element must be either wholly below or wholly above the value, and both kinds
// must occur.  src: reasoned name
bool FUN_1428edd00(FloatTable* self, int component, float value,
                   const int* indices, int count, int* below)
{
    int above = 0;
    *below = 0;

    const int* p = indices;
    for (int i = 0; i < count; ++i, ++p)
    {
        FloatElement* element = self->m_ppElements[*p];
        if (value >= element->m_fMax[component])
        {
            ++*below;
        }
        else
        {
            float fMin = element->m_fMin[component];
            if (!(fMin >= value))
                return false;
            ++above;
        }
    }

    if (*below == 0 || above == 0)
        return false;
    return true;
}
}   // namespace f4m_1428edd00

// @f4 0x1428ede90
namespace f4m_1428ede90 {
struct Object_1428ede90 {
    uint32_t flags;             
    uint32_t unk04;             
};

struct Inner_1428ede90 {
    uint8_t unk00[0x10];        
    Object_1428ede90* entries;   
    uint8_t unk18[0x08];        
    uint64_t unk20;             
    uint64_t* data;             
    uint8_t unk30[0x04];        
    uint32_t freeCount;         
    int32_t count;              
};

struct Outer_1428ede90 {
    Inner_1428ede90* inner;     
    uint8_t unk08[0x08];        
    int32_t index;              
};

union Packed_1428ede90 {
    uint64_t bits;              
    struct Parts_1428ede90 {
        uint32_t flags;         
        float value;            
    } parts;                    
};

bool FUN_1428f2310(void* allocator, Packed_1428ede90* packed);

bool FUN_1428ede90(Outer_1428ede90* outer, uint32_t flags, float value)
{
    uint32_t masked = flags & 3;

    Packed_1428ede90 packed;
    packed.parts.value = value;
    packed.parts.flags = masked;

    uint32_t slot;
    if (outer->index > outer->inner->count ||
        (outer->inner->entries[outer->index].flags & 3) != 0)
    {
        if (!FUN_1428f2310(&outer->inner->unk20, &packed))
            return false;
        slot = outer->inner->freeCount - 1;
    }
    else
    {
        slot = outer->inner->entries[outer->index].flags >> 2;
        outer->inner->data[slot] = packed.bits;
    }

    outer->inner->entries[outer->index].flags = slot << 2;

    int32_t* target = &outer->inner->count;
    if (outer->index >= outer->inner->count)
        target = &outer->index;
    outer->inner->count = *target;
    return true;
}
}   // namespace f4m_1428ede90
