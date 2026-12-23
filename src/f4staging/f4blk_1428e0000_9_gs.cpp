// src/f4staging/f4blk_1428e0000_9_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x1428e9380
namespace f4m_1428e9380 {
namespace Umbra {
struct Vector3 {
    union {
        struct {
            float x, y, z;
        };
        float coord[3];
    };
    Vector3() {}
    Vector3(float a, float b, float c) {
        coord[0] = a;
        coord[1] = b;
        coord[2] = c;
    }

    float operator[](int i) const { return coord[i]; }
};

class AABB {
  public:
    Vector3 low, high;
};
}
using Umbra::AABB;
struct Tile {
    AABB bounds;
    unsigned metadata[5], flags, version;
    unsigned cellCount : 16;
};
struct Portal {
    unsigned target, layer, x, y;
};
struct PortalRange {
    int first, count;
};
struct TileRecord {
    const Tile *tile;
    int target, cluster, next, enabled;
    void *cellData;
    const PortalRange *ranges;
    const Portal *portals;
};
struct RectList {
    void *allocator, *entries;
    int capacity, count;
};
struct SplitTree {
    int count;
    const unsigned *nodes;
    unsigned axis(int index) const {
        int bit = index * 2;
        int wordIndex = bit >> 5;
        int shift = (index & 15) * 2;
        unsigned word = nodes[wordIndex];
        return (word >> shift) & 3;
    }

    int FUN_1428e3630(int node);
};
struct FaceRect {
    float lowerX, lowerY, upperX, upperY;
    FaceRect() {}
    FaceRect(float x0, float y0, float x1, float y1) : lowerX(x0), lowerY(y0), upperX(x1), upperY(y1) {}
};
struct BitSet {
    void *allocator;
    unsigned *words;
};
namespace Umbra {
class RuntimeTomeGenerator {
  public:
    char config[0x20];
    SplitTree tree;
    char treeState[0x40];
    TileRecord *tiles;
    char generatorState[0x58];
    int *nodeToTile;
    char lookupState[0x90];
    int *tileToSlot;
    int mapCapacity, mapSize;
    void *linkState;
    RectList links;
    void *headAllocator;
    int *heads;
    AABB &getAABBByIndex(AABB &bounds, int tile);
    int FUN_1428eead0(int tile);
    int getCellBitEntry(int tile, int cell, int depth);
    void FUN_1428e9380(int tile, int node, int depth, BitSet &connected, unsigned &faces);
};
}
extern const __m128 DAT_146733710;
extern const float DAT_142c4c1a0;
extern void MergeLinkedRectangles(RectList &links, int &head, int index, int tag, int layer, __m128i &low,
                                  __m128i &high);

struct Point2i {
    int x, y;

    static __m128 toVector(Point2i p) { return _mm_cvtepi32_ps(_mm_setr_epi32(p.x, p.y, 0, 0)); }
};

void Umbra::RuntimeTomeGenerator::FUN_1428e9380(int tile, int node, int depth, BitSet &connected,
                                                unsigned &faces) {
    int splitAxis = tree.axis(node);
    if (splitAxis == 3) {
        AABB world;
        getAABBByIndex(world, tile);
        int source = nodeToTile[node];
        ptrdiff_t tileIndex = source;
        const PortalRange *ranges = tiles[tileIndex].ranges;
        if (!ranges || !tiles[tileIndex].enabled)
            return;
        const Tile *data = tiles[tileIndex].tile;
        int slotIndex = mapSize ? tileToSlot[FUN_1428eead0(tile)] : -1;
        int cell = 0;
        const AABB box = data->bounds;
        ptrdiff_t sourceSlot = slotIndex;

        FaceRect rectangles[6];
        for (int face = 0; face < 6; ++face) {
            int u = ((face >> 1) + 1) % 3;
            int v = ((face >> 1) + 2) % 3;
            rectangles[face] = FaceRect(box.low[u], box.low[v], box.high[u], box.high[v]);
        }

        int cellCount = data->cellCount;
        if (cell >= cellCount)
            return;

        const float highZ = world.high[2], highY = world.high[1], highX = world.high[0];
        const float lowZ = world.low[2], lowY = world.low[1], lowX = world.low[0];

        const float coordinateScale = DAT_142c4c1a0;
        do {
            const Portal *first = tiles[tileIndex].portals + ranges[cell].first;
            for (int j = 0; j < ranges[cell].count; ++j) {
                const Portal *portal = &first[j];
                int target = portal->target & 0x03ffffff;
                if (sourceSlot != -1) {
                    int slot = tileToSlot[target];
                    if (slot != -1) {
                        faces |= 1u << (portal->target >> 29);
                        unsigned *words = connected.words;
                        words[ptrdiff_t(slot) >> 5] |= 1u << (slot & 31);
                        continue;
                    }
                }

                int face = portal->target >> 29;
                Point2i lo = {int(portal->x >> 16), int(portal->y >> 16)};
                Point2i hi = {int(portal->x & 65535), int(portal->y & 65535)};
                const unsigned &faceFlags = (unsigned(face) << 29) | (1u << 26);
                const unsigned &tag = faceFlags | unsigned(target);
                const FaceRect &rect = rectangles[face];
                int axis = (face >> 1) & 3;
                const Umbra::Vector3 extent(highX - lowX, highY - lowY, highZ - lowZ);
                int u = (axis + 1) % 3, v = (axis + 2) % 3;
                Point2i lower, upper;
                upper.x = int((rect.upperX - world.low[u]) / extent[u] * coordinateScale);
                upper.y = int((rect.upperY - world.low[v]) / extent[v] * coordinateScale);
                lower.x = int((rect.lowerX - world.low[u]) / extent[u] * coordinateScale);
                lower.y = int((rect.lowerY - world.low[v]) / extent[v] * coordinateScale);

                const Point2i minPoint = lower, maxPoint = upper;
                __m128 origin = Point2i::toVector(minPoint);
                __m128 scale = _mm_mul_ps(_mm_sub_ps(Point2i::toVector(maxPoint), origin), DAT_146733710);
                __m128i low =
                    _mm_cvttps_epi32(_mm_add_ps(origin, _mm_mul_ps(Point2i::toVector(lo), scale)));
                __m128i high =
                    _mm_cvttps_epi32(_mm_add_ps(origin, _mm_mul_ps(Point2i::toVector(hi), scale)));

                int head = getCellBitEntry(source, cell, depth - 1);
                MergeLinkedRectangles(links, heads[head], 0, tag, portal->layer, low, high);
            }
            cellCount = data->cellCount;
        } while (++cell < cellCount);
    } else {
        if (nodeToTile[node] >= 0)
            ++depth;
        FUN_1428e9380(tile, tree.FUN_1428e3630(node) * 2 - 1, depth, connected, faces);
        FUN_1428e9380(tile, tree.FUN_1428e3630(node) * 2, depth, connected, faces);
    }
}
}   // namespace f4m_1428e9380

// @f4 0x1428e9ce0
namespace f4m_1428e9ce0 {
// Estimates the byte size of a runtime tome built from the given tomes and generator tiles: gathers the tiles'
// sizes, then counts the tome header allocation with a counting allocator.

namespace Umbra
{
class ImpTome;

template <class T> class Array
{
private:
    void* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

class CountingAllocator
{
public:
    CountingAllocator() : m_limit(0x7fffffff), m_used(0) {}

    void* FUN_1429034e0(size_t size, const char* info);

    unsigned long long m_limit;
    unsigned long long m_used;
};

class RuntimeTomeGenerator
{
public:
    struct GeneratorTile
    {
        void* tome;
        int x;
        int y;
        int index;
        int minLevel;
        int maxLevel;
        void* result;
        void* extra;
    };
    struct TileSizes
    {
        unsigned int sizes[4];
    };

private:
    static unsigned long long estimateTomeSize(const ImpTome** tomes, int count, const Array<GeneratorTile>& tiles);
};

void FUN_1428e9a80(const ImpTome** tomes, int count, const Array<RuntimeTomeGenerator::GeneratorTile>& tiles,
                   RuntimeTomeGenerator::TileSizes* sizes);

// src: PDB 1.10.155 0x1428e9ce0
unsigned long long RuntimeTomeGenerator::estimateTomeSize(const ImpTome** tomes, int count, const Array<GeneratorTile>& tiles)
{
    TileSizes sizes;
    FUN_1428e9a80(tomes, count, tiles, &sizes);
    CountingAllocator counter;
    counter.FUN_1429034e0(0x150, 0);
    return counter.m_used + 16;
}
}
}   // namespace f4m_1428e9ce0
