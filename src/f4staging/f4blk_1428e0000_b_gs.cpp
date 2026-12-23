// src/f4staging/f4blk_1428e0000_b_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <stddef.h>

// @f4 0x1428eb8d0
namespace f4m_1428eb8d0 {
struct CellRange
{
    int first, count;
};

struct PackedPortal
{
    unsigned target;
    unsigned short flags, cell;
    unsigned x, y;

    bool isInternal() const { return ((target >> 28) & 1) == 0; }

    unsigned node() const { return target & 0x3ffffff; }
};
struct Portal;

template <class T> struct Buffer
{
    void* allocator;
    T* entries;
    int capacity, count;

    T& operator[](int i) const { return entries[i]; }

    void removeSwap(int i)
    {
        entries[i] = entries[count - 1];
        --count;
    }
};

struct SplitTree
{
    int count;
    const unsigned* nodes;
    const unsigned* ranks;
    const char* splitBase;
    unsigned splitOffset;
    int splitCapacity, splitCount;
    const char* leafBase;
    unsigned leafOffset;
    unsigned rankInfo[5];
    int bitWidth;
    float bounds[6];
};

struct BoundaryBuilder
{
    Buffer<Portal>* portals;
    Buffer<int>* heads;
    int face;
    float bounds[6];
    const SplitTree* tree;
    const unsigned* bits;
    int width, empty, plane, projection[3];
};

struct PortalBuilder
{
    Buffer<Portal>* portals;
    Buffer<int>* heads;
    int face;
    float bounds[6];
    const SplitTree* first;
    const unsigned* firstBits;
    int firstWidth, firstMask;
    const SplitTree* second;
    const unsigned* secondBits;
    int secondWidth, index, secondMask, plane, projection[3];
    PortalBuilder(Buffer<Portal>*, Buffer<int>*, const SplitTree&, const SplitTree&, int, int);
};

struct RectList : Buffer<Portal>
{
};

extern void MergeLinkedRectangles(RectList&, int&, int, int, int, __m128i&, __m128i&);
extern BoundaryBuilder* FUN_1428e5280(BoundaryBuilder*, Buffer<Portal>*, Buffer<int>*, const SplitTree*,
                                      int);
extern const __m128i DAT_146733720;

namespace Umbra
{
struct Vector3
{
    union {
        struct
        {
            float x, y, z;
        };

        float v[3];
    };

    float operator[](int i) const { return v[i]; }

    Vector3() {}

    Vector3(float a, float b, float c) : x(a), y(b), z(c) {}

    Vector3 operator-(const Vector3& rhs) const { return Vector3(x - rhs.x, y - rhs.y, z - rhs.z); }
};

struct Int2
{
    int x, y;
};

struct FaceBounds
{
    float minX, minY, maxX, maxY;
};

class AABB
{
  public:
    Vector3 low, high;

    const Vector3& getMin() const { return low; }

    const Vector3& getMax() const { return high; }

    FaceBounds project(int face) const
    {
        int normal = face >> 1;
        FaceBounds rect;
        int x = (normal + 1) % 3;
        rect.minX = getMin()[x];
        int y = (normal + 2) % 3;
        rect.minY = getMin()[y];
        rect.maxX = getMax()[x];
        rect.maxY = getMax()[y];
        return rect;
    }

    static bool positive(int face) { return (face & 1) != 0; }

    int sharedFace(const AABB& other) const
    {
        for (int face = 0; face < 6; ++face)
        {
            if (positive(face) ? getMax()[face / 2] == other.getMin()[face / 2]
                               : getMin()[face / 2] == other.getMax()[face / 2])
                return face;
        }
        return -1;
    }
};

struct TomeHeader
{
    char header[0x34];
    unsigned short cellCount;
};

struct InputTile
{
    const TomeHeader* tile;
    int node;
    char tileState[20];
    const CellRange* cells;
    const PackedPortal* portals;
};

struct GeneratedTile
{
    AABB bounds;
    int node, faceMask;
    const CellRange* cells;
    const PackedPortal* portals;
};

struct TileLinks
{
    int tile, faces, count;
    char linkState[20];
};

struct TomeCollection
{
    void* allocator;
    const unsigned char* base;
    unsigned linksOffset;

    const TileLinks* links() const
    {
        if (!linksOffset)
            return 0;
        return reinterpret_cast<const TileLinks*>(base + linksOffset);
    }
};

static inline __m128i selectLanes(__m128i mask, __m128i yes, __m128i no)
{
    return _mm_or_si128(_mm_andnot_si128(mask, no), _mm_and_si128(yes, mask));
}

class RuntimeTomeGenerator
{
  public:
    char buildState[0x68];
    Buffer<InputTile> inputs;
    char treeState[0x48];
    Buffer<int> nodeToTile;
    Buffer<GeneratedTile> generated;
    char mappingState[0x68];
    Buffer<int> previous;
    int builtFaces, copiedFaces;
    RectList portals;
    Buffer<int> heads;
    AABB& getAABBByIndex(AABB&, int);
    SplitTree FUN_1428ecc40(int tile, int face);

    __forceinline void mergePortals(RectList& output, const CellRange* cells, const PackedPortal* packed,
                                    int count, int node, int otherNode, int face, int plane, __m128 scale,
                                    __m128 offset)
    {
        for (int cell = 0; cell < count; ++cell)
        {
            const PackedPortal* first = packed + cells[cell].first;
            for (int j = 0; j < cells[cell].count; ++j)
            {
                const PackedPortal& p = first[j];
                if (!p.isInternal() || p.node() != unsigned(node))
                    continue;
                __m128i start = _mm_set_epi32(0, 0, p.y >> 16, p.x >> 16);
                __m128i end = _mm_set_epi32(0, 0, p.y & 65535, p.x & 65535);
                start = _mm_cvttps_epi32(_mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(start), scale), offset));
                end = _mm_cvttps_epi32(_mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(end), scale), offset));
                __m128i zero = _mm_setzero_si128();
                start = selectLanes(_mm_cmpgt_epi32(start, zero), start, zero);
                end = selectLanes(_mm_cmpgt_epi32(end, DAT_146733720), DAT_146733720, end);
                MergeLinkedRectangles(output, heads[p.cell], 0, (unsigned(face) << 29) | otherNode,
                                      (unsigned(cell) << 16) | plane, start, end);
            }
        }
    }

    void FUN_1428eb8d0(int tile, Buffer<int>& neighbors, const TomeCollection* old, int& reused);
};

// Connect adjacent tiles or reuse rectangles from the previous collection.
void RuntimeTomeGenerator::FUN_1428eb8d0(int tile, Buffer<int>& neighbors, const TomeCollection* old,
                                         int& reused)
{
    reused = 0;
    int node =
        tile >= inputs.count ? generated.entries[ptrdiff_t(tile) - inputs.count].node : inputs[tile].node;
    AABB bounds;
    getAABBByIndex(bounds, tile);
    int oldIndex = -1;
    const TileLinks* links = 0;
    if (previous.count)
    {
        oldIndex = previous[node];
        const TileLinks* tiles = old->links();
        if (oldIndex != -1 && !tiles[oldIndex].count)
            oldIndex = -1;
        else
            links = tiles + oldIndex;
    }
    if (tile >= inputs.count)
    {
        const int& faces = generated.entries[ptrdiff_t(tile) - inputs.count].faceMask;
        if (faces)
        {
            int previousFaces = 0;
            if (links)
                previousFaces = links->faces;
            int mask = faces;
            reused |= mask & previousFaces;
            mask &= ~previousFaces;
            for (int face = 0; face < 6; ++face)
            {
                if (mask & (1 << face))
                {
                    SplitTree tree = FUN_1428ecc40(tile, face);
                    BoundaryBuilder builder;
                    FUN_1428e5280(&builder, &portals, &heads, &tree, face);
                }
            }
        }
    }
    for (int i = 0; i < neighbors.count; ++i)
    {
        int otherNode = neighbors[i];
        int neighbor = nodeToTile[otherNode];
        if (oldIndex != -1 && previous[otherNode] != -1)
        {
            AABB other;
            getAABBByIndex(other, neighbor);
            int face = bounds.sharedFace(other);
            if (face != -1)
                reused |= 1 << face;
            continue;
        }
        neighbors.removeSwap(i--);
        if (otherNode < node)
        {
            ++copiedFaces;
            const CellRange* cells;
            const PackedPortal* packed;
            int count;
            if (neighbor >= inputs.count)
            {
                ptrdiff_t index = ptrdiff_t(neighbor) - inputs.count;
                count = 1;
                cells = generated.entries[index].cells;
                packed = generated.entries[index].portals;
            }
            else
            {
                count = inputs[neighbor].tile->cellCount;
                cells = inputs[neighbor].cells;
                packed = inputs[neighbor].portals;
            }
            if (!cells || !packed)
                continue;
            RectList& output = portals;
            int face, plane;
            __m128 scale, offset;
            {
                AABB current;
                getAABBByIndex(current, tile);
                AABB other;
                getAABBByIndex(other, neighbor);
                face = current.sharedFace(other);
                plane = (face & 1) * 65535;
                int normal = face >> 1;
                int u = ((normal & 3) + 1) % 3, v = (u + 1) % 3;
                FaceBounds rect = current.project(face);
                Vector3 extent = other.getMax() - other.getMin();
                Int2 low, high;
                high.x = int((rect.maxX - other.getMin()[u]) / extent[u] * 65535.0f);
                high.y = int((rect.maxY - other.getMin()[v]) / extent[v] * 65535.0f);
                low.x = int((rect.minX - other.getMin()[u]) / extent[u] * 65535.0f);
                low.y = int((rect.minY - other.getMin()[v]) / extent[v] * 65535.0f);
                const Int2 size = {high.x - low.x, high.y - low.y};
                const Int2 origin = low;
                scale = _mm_setr_ps(65535.0f / size.x, 65535.0f / size.y, 0, 0);
                offset = _mm_mul_ps(_mm_setr_ps(-float(origin.x), -float(origin.y), 0, 0), scale);
            }
            mergePortals(output, cells, packed, count, node, otherNode, face, plane, scale, offset);
        }
        else
        {
            AABB other;
            getAABBByIndex(other, neighbor);
            int face = bounds.sharedFace(other);
            if (face != -1)
            {
                ++builtFaces;
                SplitTree left = FUN_1428ecc40(tile, face);
                SplitTree right = FUN_1428ecc40(neighbor, face ^ 1);
                PortalBuilder builder(&portals, &heads, left, right, face, otherNode);
            }
        }
    }
}
} // namespace Umbra
}   // namespace f4m_1428eb8d0
