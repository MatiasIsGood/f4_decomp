// src/f4staging/f4blk_1428e0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x1428e20b0
namespace f4m_1428e20b0 {
struct Options {
  void *object;
  uint32_t value;
};

void FUN_1428e2190(Options *options);

void FUN_1428e20b0(void *object, void *source, uint32_t value) {
  Options options;
  options.object = object;
  options.value = value;
  FUN_1428e2190(&options);
}
}   // namespace f4m_1428e20b0

// @f4 0x1428e20f0
namespace f4m_1428e20f0 {
// Clears the bits in [first, last) of a packed bit array.
void FUN_1428e20f0(uint32_t* bits, int first, int last)
{
    int remaining = last - first;
    uint32_t* word = bits + (first >> 5);
    int shift = first & 0x1f;
    uint32_t mask = ~((1u << shift) - 1);
    if (mask != 0xffffffffu && ((first ^ last) & 0xffffffe0) != 0)
    {
        *word++ &= ~mask;
        remaining += shift - 0x20;
        mask = 0xffffffffu;
    }
    if (remaining >= 0x20)
    {
        uint64_t count = (uint32_t)remaining >> 5;
        __stosd((unsigned long*)word, 0, count);
        word += count;
        remaining -= (int)count * 0x20;
    }
    if (remaining != 0)
        *word &= ~(((1u << (last & 0x1f)) - 1) & mask);
}
}   // namespace f4m_1428e20f0

// @f4 0x1428e2190
namespace f4m_1428e2190 {
static int leafCount(unsigned pairs) {
    // Leaves have both bits set. Count one low bit for each such pair.
    pairs &= (pairs >> 1) & 0x55555555;
    pairs = (pairs & 0x33333333) + ((pairs >> 2) & 0x33333333);
    pairs = (pairs + (pairs >> 4)) & 0x0f0f0f0f;
    pairs += pairs >> 8;
    return (pairs + (pairs >> 16)) & 255;
}

struct RankDirectory {
    unsigned* table;
    unsigned count;

    unsigned largeCount() const { return count >> 16; }
    unsigned mediumCount() const { return (count >> 8) - largeCount(); }
    unsigned smallCount() const { return (count >> 4) - (count >> 8); }
    unsigned mediumWords() const { return (mediumCount() + 1) >> 1; }
    unsigned smallWords() const { return (smallCount() + 3) >> 2; }
    void FUN_1428e2190(const unsigned* input);
};

void RankDirectory::FUN_1428e2190(const unsigned* input) {
    if (!count) return;
    unsigned words = static_cast<int>(2 * count + 31) >> 5;
    int large = 0;
    int medium = 0;
    int small = 0;
    unsigned largeBase = 0;
    unsigned mediumBase = 0;
    unsigned total = 16 - leafCount(input[0]);
    memset(table, 0, sizeof(unsigned) * (largeCount() + mediumWords() + smallWords()));
    for (unsigned word = 1; word < words; ++word) {
        if (!(word & 4095)) {
            table[large++] = total;
            largeBase = total;
            mediumBase = total;
        } else if (!(word & 15)) {
            unsigned offset = static_cast<unsigned short>(total - largeBase);
            mediumBase = total;
            int shift = (medium & 1) * 16;
            unsigned& destination = table[static_cast<int>(largeCount()) + (medium >> 1)];
            destination |= ((offset & 255) << shift) | ((offset >> 8) << (shift + 8));
            ++medium;
        } else {
            unsigned offset = static_cast<unsigned char>(total - mediumBase);
            table[static_cast<int>(largeCount() + mediumWords()) + (small >> 2)] |= offset << ((small & 3) * 8);
            ++small;
        }
        total += 16 - leafCount(input[word]);
    }
}
}   // namespace f4m_1428e2190

// @f4 0x1428e2450
namespace f4m_1428e2450 {
struct KDTree
{
    struct Node;
};

struct AABB;
struct TreeTraversal;

struct Vector3
{
    float x;
    float y;
    float z;
};

extern "C" void FUN_1428e3180(TreeTraversal*, const KDTree&, const AABB&);
extern "C" bool FUN_1428e33c0(__int64, __int64, __int64);

struct NodeLocator
{
    Vector3 position;
    float pad0;
    float traversal;
    uint8_t pad1[0x688 - 0x14];
    uint8_t finding;

    bool FUN_1428e2450(const KDTree& tree, const AABB& bounds,
                      const Vector3& point, KDTree::Node& node);
};

static __forceinline void setup(float* traversal, const KDTree& tree,
                                const AABB& bounds, __m128 x, __m128 y, __m128 z)
{
    _mm_store_ss(traversal - 4, x);
    _mm_store_ss(traversal - 3, y);
    _mm_store_ss(traversal - 2, z);
    FUN_1428e3180(reinterpret_cast<TreeTraversal*>(traversal), tree, bounds);
}

bool NodeLocator::FUN_1428e2450(const KDTree& tree, const AABB& bounds,
                              const Vector3& point, KDTree::Node& node)
{
    __m128 x = _mm_load_ss(&point.x);
    __m128 y = _mm_load_ss(&point.y);
    __m128 z = _mm_load_ss(&point.z);
    setup(&traversal, tree, bounds, x, y, z);

    __int64 foundNode = reinterpret_cast<__int64>(&node);
    __int64 locator = reinterpret_cast<__int64>(this);
    finding = 1;
    __int64 slotAddress;
    {
        __int64 traversalSlot;
        slotAddress = reinterpret_cast<__int64>(&traversalSlot);
    }
    return FUN_1428e33c0(locator, foundNode, slotAddress);
}
}   // namespace f4m_1428e2450

// @f4 0x1428e2570
namespace f4m_1428e2570 {
namespace box_geometry {
struct Point {
    float x;
    float y;
    float z;

    Point(float x, float y, float z) : x(x), y(y), z(z) {}
};

struct Extent {
    float x;
    float y;
    float z;
    float w;
};

struct Bounds {
    Extent low;
    Extent high;
};
}

// src: emits both endpoints of all twelve bounds edges, grouped by axis.
void WriteBoxEdgeVertices(const box_geometry::Bounds* bounds, box_geometry::Point* vertices) {
    using box_geometry::Point;
    const box_geometry::Extent& lo = bounds->low;
    const box_geometry::Extent& hi = bounds->high;

    // Edges parallel to X.
    vertices[0] = Point(lo.x, lo.y, lo.z);
    vertices[1] = Point(hi.x, lo.y, lo.z);
    vertices[2] = Point(lo.x, hi.y, lo.z);
    vertices[3] = Point(hi.x, hi.y, lo.z);
    vertices[4] = Point(lo.x, lo.y, hi.z);
    vertices[5] = Point(hi.x, lo.y, hi.z);
    vertices[6] = Point(lo.x, hi.y, hi.z);
    vertices[7] = Point(hi.x, hi.y, hi.z);

    // Edges parallel to Y.
    vertices[8] = Point(lo.x, lo.y, lo.z);
    vertices[9] = Point(lo.x, hi.y, lo.z);
    vertices[10] = Point(lo.x, lo.y, hi.z);
    vertices[11] = Point(lo.x, hi.y, hi.z);
    vertices[12] = Point(hi.x, lo.y, lo.z);
    vertices[13] = Point(hi.x, hi.y, lo.z);
    vertices[14] = Point(hi.x, lo.y, hi.z);
    vertices[15] = Point(hi.x, hi.y, hi.z);

    // Edges parallel to Z.
    vertices[16] = Point(lo.x, lo.y, lo.z);
    vertices[17] = Point(lo.x, lo.y, hi.z);
    vertices[18] = Point(lo.x, hi.y, lo.z);
    vertices[19] = Point(lo.x, hi.y, hi.z);
    vertices[20] = Point(hi.x, lo.y, lo.z);
    vertices[21] = Point(hi.x, lo.y, hi.z);
    vertices[22] = Point(hi.x, hi.y, lo.z);
    vertices[23] = Point(hi.x, hi.y, hi.z);
}
}   // namespace f4m_1428e2570

// @f4 0x1428e28f0
namespace f4m_1428e28f0 {
namespace Umbra
{
class KDTree
{
 public:
    static int getLUTSize(int numNodes);
};

// src: PDB 1.10.155 0x1428e28f0 (Umbra::KDTree::getLUTSize)
int KDTree::getLUTSize(int numNodes)
{
    unsigned int n = (unsigned int)numNodes;
    unsigned int level16 = n >> 16;
    unsigned int level8 = n >> 8;
    unsigned int level4 = n >> 4;
    return (int)((level16 + ((level8 - level16 + 1) >> 1) + ((level4 - level8 + 3) >> 2)) * sizeof(unsigned int));
}
}
}   // namespace f4m_1428e28f0

// @f4 0x1428e2920
namespace f4m_1428e2920 {
struct Local_1428e2920 {
    uint64_t unk00;
    uint32_t count;
};

struct Source_1428e2920 {
    uint32_t count;
    uint32_t unk04;
    uint32_t* words;
    uint64_t unk10;
};

uint32_t FUN_1428e32d0(Local_1428e2920* local, uint32_t index);

uint32_t FUN_1428e2920(Source_1428e2920* source, uint32_t index)
{
    uint64_t unk10 = source->unk10;
    uint32_t i = index + 1;
    uint32_t* words = source->words;
    Local_1428e2920 local;
    local.unk00 = unk10;
    uint32_t count = source->count;
    local.count = count;

    uint32_t doubled = i * 2;
    uint32_t low = i & 0xf;
    uint32_t mask = (1u << (low * 2)) - 1;
    int64_t wordIndex = (int64_t)(int)doubled >> 5;
    uint32_t bits = words[wordIndex] & mask;

    uint32_t packed = bits;
    packed &= (packed >> 1) & 0x55555555u;
    packed = (packed & 0x33333333u) + ((packed >> 2) & 0x33333333u);
    packed = (packed + (packed >> 4)) & 0x0f0f0f0fu;
    packed = packed + (packed >> 8);

    uint32_t base = FUN_1428e32d0(&local, i);
    uint32_t sum = packed + (packed >> 16);
    uint32_t used = sum & 0xff;
    uint32_t result = base + (low - used);
    return result * 2 - 1;
}
}   // namespace f4m_1428e2920

// @f4 0x1428e2f90
namespace f4m_1428e2f90 {
// The rank bit-vector context.  src: reasoned name
struct RankContext
{
    void* m_pBits;       // 0x00
    uint32_t m_uiCount;  // 0x08
};

// The 2-bit tag table.  src: reasoned name
struct TagTable
{
    uint32_t m_uiCount;   // 0x00
    uint32_t m_uiPad04;   // 0x04
    uint32_t* m_pTags;    // 0x08
    void* m_pBits;        // 0x10
};

// Counts the full 2-bit tags before the given position.  src: reasoned name
extern "C" int32_t FUN_1428e32d0(RankContext* pContext, int32_t iIndex);

// Counts the full 2-bit tags in a word.  src: reasoned name
inline uint32_t CountFullTags(uint32_t uiValue)
{
    uiValue &= (uiValue >> 1) & 0x55555555u;
    uiValue = (uiValue & 0x33333333u) + ((uiValue >> 2) & 0x33333333u);
    uiValue = (uiValue + (uiValue >> 4)) & 0x0F0F0F0Fu;
    uiValue = uiValue + (uiValue >> 8);
    uiValue = uiValue + (uiValue >> 16);
    return uiValue;
}

// Maps a table index to its compacted slot.  src: reasoned name
int32_t FUN_1428e2f90(TagTable* self, int32_t iIndex)
{
    RankContext kContext;
    kContext.m_pBits = self->m_pBits;
    kContext.m_uiCount = self->m_uiCount;

    int32_t i = iIndex + 1;
    uint32_t uiMask = 1u << ((i & 0xf) * 2);
    uint32_t uiTags = self->m_pTags[(i * 2) >> 5] & (uiMask - 1);
    uint32_t uiFull = CountFullTags(uiTags);

    int32_t iRank = FUN_1428e32d0(&kContext, i);
    return (iRank + ((i & 0xf) - (int32_t)(uiFull & 0xFF))) * 2;
}
}   // namespace f4m_1428e2f90
