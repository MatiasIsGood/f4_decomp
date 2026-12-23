// src/f4staging/f4blk_142910000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1429153b0
namespace f4m_1429153b0 {
typedef int64_t code_t(...);

uint16_t FUN_142914be0(void* self);

struct Cell
{
    uint16_t next; // +0x0
    uint8_t pad0[2]; // +0x2
    uint16_t value; // +0x4
    uint8_t pad1[0x12]; // +0x6
};

struct PortalCuller
{
    uint8_t padding[0x9a8]; // +0x0
    Cell* volatile table; // +0x9a8
    uint16_t freeCell; // +0x9b0
};

uint16_t FUN_1429153b0(PortalCuller* self, int index)
{
    Cell* cells = self->table;
    uint16_t cell = self->freeCell;
    if (cell != 0)
    {
        self->freeCell = cells[cell].next;
    }
    else
    {
        cell = FUN_142914be0(self);
        if (cell == 0)
        {
            return 0;
        }
    }
    self->table[cell].value = (uint16_t)index;
    return cell;
}
}   // namespace f4m_1429153b0

// @f4 0x1429154e0
namespace f4m_1429154e0 {
struct Object_1429154e0 {
    char pad00[0x30];
    float value;  // 30
};
Object_1429154e0* FUN_142904e50();

// The float at +0x30 of the object FUN_142904e50 returns.
float FUN_1429154e0()
{
    return FUN_142904e50()->value;
}
}   // namespace f4m_1429154e0

// @f4 0x142915670
namespace f4m_142915670 {
struct CoverageResult_142915670 {
    uint16_t index;
    uint16_t unk02;
};

struct CoverageTable_142915670 {
    uint64_t unk00;
    uint8_t* bits;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    int32_t stride;
};

struct CoverageData_142915670 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    CoverageTable_142915670* table;
    int32_t count;
};

struct CoverageInner_142915670 {
    CoverageData_142915670* data;
};

struct CoverageMap_142915670 {
    CoverageInner_142915670* inner;
    uint8_t unk08[0x48];
    uint16_t* output;
    uint8_t unk58[0x680];
    CoverageResult_142915670 results[40];
    int32_t count;
    int32_t cachedValue;
};

int32_t FUN_142915670(CoverageMap_142915670* map, int32_t value)
{
    if (value == map->cachedValue)
        return map->results[map->count].index;

    CoverageData_142915670* data = map->inner->data;
    int32_t total = static_cast<int32_t>(data->count);
    uint32_t found = 0;
    CoverageTable_142915670* table = data->table;
    int32_t product = total * value;
    map->count = 0;
    int32_t wordIndex = product >> 5;
    product &= 0x1f;
    int32_t remaining = total;
    int32_t resultIndex = static_cast<int32_t>(found) + 1;
    map->cachedValue = value;
    int64_t wordCursor = static_cast<int64_t>(wordIndex);

    uint16_t highMask;
    uint16_t lowMask;

    if (total == 0)
        goto finish;

    highMask = 0x7fff;
    lowMask = 0x3fff;

    while (true)
    {
        int64_t currentWord = wordCursor;
        int32_t bitsAvail = 32 - product;
        ++wordCursor;
        int32_t stride = table->stride;
        int32_t* chosen = (bitsAvail <= remaining) ? &bitsAvail : &remaining;
        int32_t shift = product;
        int32_t bitCount = *chosen;
        uint8_t* bits = table->bits;
        int64_t offset = stride * currentWord;
        uint32_t word = *reinterpret_cast<uint32_t*>(bits + offset);
        remaining -= bitCount;
        word >>= shift;

        if (bitCount != 0)
        {
            do
            {
                --bitCount;
                uint16_t* output = map->output;
                uint32_t bit = word;
                int64_t index = resultIndex;
                bit &= 1;
                uint16_t* slot = &output[index];

                if (found != 0)
                {
                    if ((*slot & highMask) == 0)
                    {
                        map->results[map->count].index = static_cast<uint16_t>(resultIndex);
                        ++map->count;
                    }
                    uint16_t masked = static_cast<uint16_t>(*slot & lowMask);
                    ++masked;
                    resultIndex = static_cast<int32_t>(masked) - static_cast<int32_t>(bit);
                }
                found |= bit;
                word >>= 1;
            } while (bitCount != 0);
        }

        product = 0;
        if (remaining == 0)
            break;
    }

finish:
    map->results[map->count].index = static_cast<uint16_t>(resultIndex);
    return resultIndex;
}
}   // namespace f4m_142915670

// @f4 0x142915920
namespace f4m_142915920 {
// src: reasoned names from the tree data, bounds, and initialization state
struct TreeData
{
    int count;
    const uint8_t* nodes;
    const void* splits;
    const void* leaves;
    const void* lookup;
    const void* auxiliary;
};

struct TreeBounds
{
    float minX;
    float minY;
    float minZ;
    float maxX;
    float maxY;
    float maxZ;
};

union BoundMetadata
{
    float component;
    uint32_t bits;
    struct
    {
        uint8_t level;
        uint8_t axis;
        uint8_t mask;
        uint8_t depth;
    } fields;
};

struct TraversalBound
{
    float x;
    float y;
    float z;
    BoundMetadata metadata;

    void CopyFrom(const TraversalBound& bound)
    {
        x = bound.x;
        y = bound.y;
        z = bound.z;

    }
};

struct TraversalBounds
{
    TraversalBound minimum;
    TraversalBound maximum;
};

struct TreeTraversal
{
    TreeData tree;
    int index;
    TraversalBound minimum;
    TraversalBound maximum;
};

// src: reasoned name for initialization of a tree traversal
void FUN_142915920(TreeTraversal* traversal, const TreeData& tree, const TreeBounds& bounds)
{
    traversal->index = -1;
    traversal->tree = tree;

    if (tree.count != 0)
    {
        TraversalBounds root;
        const uint8_t axis = *tree.nodes & 3;
        root.minimum.metadata.bits = 0;
        root.maximum.metadata.fields.level = 0;
        root.maximum.metadata.fields.mask = 0x3f;
        root.maximum.metadata.fields.depth = 0;
        root.maximum.metadata.fields.axis = axis;
        root.minimum.x = bounds.minX;
        root.minimum.y = bounds.minY;
        root.minimum.z = bounds.minZ;
        root.maximum.x = bounds.maxX;
        root.maximum.y = bounds.maxY;
        root.maximum.z = bounds.maxZ;
        traversal->minimum.CopyFrom(root.minimum);
        traversal->minimum.metadata.component = root.minimum.metadata.component;
        traversal->maximum.CopyFrom(root.maximum);
        traversal->maximum.metadata.component = root.maximum.metadata.component;
        traversal->index = 0;
    }
}
}   // namespace f4m_142915920

// @f4 0x1429159f0
namespace f4m_1429159f0 {
// Target: FUN_1429159f0 (156 bytes)

typedef unsigned int u32;
typedef unsigned long long u64;

struct Range { u64 q; u32 offset; u32 stride; u32 count; };
static inline Range MakeRange(u64 q, u32 o, u32 c) { Range r; r.q = q; r.offset = o; r.stride = 16; r.count = c; return r; }

struct Hdr2 { char pad[8]; u32 count; u32 base; };
struct Hdr1 { char pad[0x3c]; u32 base; };

struct Src {
    char pad[0x18];
    u64 q18;
    char pad2[0x10];
    Hdr1* h30;
    Hdr2* h38;
};

struct Idx { u32 index; u32 count; };

struct Out {
    u64 pad0;
    char* ptr;
    u32 count;
    u32 pad14;
    Range range;
    bool flag;
};

u32 FUN_1429159f0(Out* out, Src* src, Idx* a, Idx* b)
{
    out->range.count = 0;
    out->flag = false;
    if (b) {
        Hdr2* h = src->h38;
        if (h && h->count != 0) {
            out->range = MakeRange(src->q18, b->index * 16 + h->base, b->count);
        }
    }
    Hdr1* h1 = src->h30;
    u32 cnt = a->count;
    u32 off = a->index * 16 + h1->base;
    char* p = off == 0 ? 0 : (char*)h1 + off;
    out->ptr = p;
    u32 n = p ? cnt : 0;
    out->count = n;
    _mm_prefetch(p, _MM_HINT_T0);
    return n;
}
}   // namespace f4m_1429159f0

// @f4 0x142915f70
namespace f4m_142915f70 {
namespace Umbra
{
class PortalCuller
{
 public:
    class CellData
    {
     public:
        unsigned short m_next;
        unsigned short m_prev;
        unsigned short m_tile;
        unsigned short m_pad;
        unsigned char m_buffer[16];
    };
};

template <class T, class I> class DoublyLinkedList
{
 public:
    void insertBefore(I node, I before);

 private:
    T* m_nodes;
};

template <class T, class I> void DoublyLinkedList<T, I>::insertBefore(I node, I before)
{
    T& n = m_nodes[node];
    T& b = m_nodes[before];
    n.m_prev = b.m_prev;
    n.m_next = before;
    m_nodes[b.m_prev].m_next = node;
    b.m_prev = node;
}

// src: PDB 1.10.155 0x142915f70 (Umbra::DoublyLinkedList<Umbra::PortalCuller::CellData, unsigned short>::insertBefore)
template void DoublyLinkedList<PortalCuller::CellData, unsigned short>::insertBefore(unsigned short node, unsigned short before);
}
}   // namespace f4m_142915f70
