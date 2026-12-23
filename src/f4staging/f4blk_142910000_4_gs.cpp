// src/f4staging/f4blk_142910000_4_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x142914100
namespace f4m_142914100 {
namespace Umbra
{
struct KDTree
{
    static int getLUTSize(int);
};
} // namespace Umbra
bool UmbraAABBOverlaps(const float*, const float*);

struct Vec3
{
    float x, y, z;
    Vec3() {}
    Vec3(float a, float b, float c) : x(a), y(b), z(c) {}
};
struct Bounds
{
    Vec3 low, high;
};

struct DataArray
{
    const char* base;
    unsigned offset;
    int stride;
    int count;
    DataArray(const void* ptr, unsigned off, int bytes, int size)
        : base(static_cast<const char*>(ptr)), offset(off), stride(bytes), count(size)
    {
    }
};

struct SpatialTree
{
    unsigned nodeCount;
    const unsigned* nodes;
    const unsigned* ranks;
    DataArray splits;
    SpatialTree() : splits(0, 0, 0, 0) {}
    SpatialTree(int n, const unsigned* data, const DataArray& planes)
        : nodeCount(n), nodes(data), ranks(data + unsigned((n * 2 + 31) >> 5)), splits(planes)
    {
    }
};

struct NodeInfo
{
    unsigned char reserved;
    unsigned char type;
    unsigned char mask, flags;
};

// Each fourth component carries the node index or traversal flags.
struct NodeBounds
{
    Vec3 low;
    union {
        int node;
        float lowW;
    };
    Vec3 high;
    union {
        NodeInfo info;
        float highW;
    };
    NodeBounds() : low(0, 0, 0), node(-1), high(0, 0, 0) {}
};
struct StackEntry : NodeBounds
{
    unsigned char traversalState[4];
    unsigned char depth;
};

struct TreeDesc
{
    Bounds bounds;
    unsigned nodesAndFlags;
    unsigned nodesOffset;
    unsigned nodeMetadata;
    unsigned planeCount;
    unsigned planeOffset;
};
struct Traverser
{
    SpatialTree tree;
    int top;
    StackEntry stack[40];
};

struct Query
{
    const float* data;
    int mode;
};
struct Inner
{
    char context[0x40];
    void* hook;
};
struct Host
{
    Inner* inner;
    char pool[0x2c];
    int status;
    unsigned flags;
};

extern const unsigned* FUN_142904e20(void* pool, const DataArray* req, int first, int count);
extern int FUN_1428e3630(Traverser* self, int index);
extern int FUN_1428e3c60(const TreeDesc* desc, int index, void* table);
struct Handle;
extern void FUN_142911a10(void* env, const Handle& arg, int index);
extern void FUN_142905950(Host* host, const TreeDesc* desc, int index);
extern bool FUN_14291ebf0(const float* box, const float* q);
extern void FUN_1428e1da0(Traverser* self, int axes, float split, bool visitBoth, unsigned char leftDepth,
                          unsigned char rightDepth);
extern void FUN_1429058e0(void* pool, const unsigned* ptr);

struct Handle
{
    unsigned lo, hi;
    Handle(unsigned a, unsigned b) : lo(a), hi(b) {}
};
struct SharedData
{
    char header[0x4a0];
    unsigned table[1];
};
struct Env
{
    Host* host;
    SharedData* shared;
};
struct Visitor
{
    Env* env;
    Query* query;
};

// Visits the leaves that intersect the query bounds.
bool FUN_142914100(Visitor* visitor, Handle handle, const TreeDesc* desc)
{
    int nodeCount = desc->nodesAndFlags >> 5;
    DataArray request(desc, desc->nodesOffset, 4,
                      ((nodeCount * 2 + 31) >> 5) + (Umbra::KDTree::getLUTSize(nodeCount) >> 2));
    const unsigned* words = FUN_142904e20(visitor->env->host->pool, &request, 0, -1);
    if (!words)
    {
        visitor->env->host->status = 2;
        return false;
    }
    Traverser traversal;
    Bounds bounds;
    bounds.low.x = desc->bounds.low.x;
    bounds.low.y = desc->bounds.low.y;
    bounds.low.z = desc->bounds.low.z;
    bounds.high.x = desc->bounds.high.x;
    bounds.high.y = desc->bounds.high.y;
    bounds.high.z = desc->bounds.high.z;
    traversal.tree =
        SpatialTree(desc->nodesAndFlags >> 5, words, DataArray(desc, desc->planeOffset, 4, desc->planeCount));
    traversal.top = -1;
    if (traversal.tree.nodeCount)
    {
        NodeBounds root;
        root.node = 0;
        root.low = bounds.low;
        root.high = bounds.high;
        NodeInfo& info = root.info;
        info.reserved = 0;
        info.type = traversal.tree.nodes[0] & 3;
        info.mask = 0x3f;
        info.flags = 0;
        traversal.top = 0;
        StackEntry& entry = traversal.stack[0];

        entry.low.x = root.low.x;
        entry.low.y = root.low.y;
        entry.low.z = root.low.z;
        entry.lowW = root.lowW;
        entry.high.x = root.high.x;
        entry.high.y = root.high.y;
        entry.high.z = root.high.z;
        entry.highW = root.highW;
    }
    bool found = false;
    while (traversal.top != -1)
    {
        StackEntry& entry = traversal.stack[traversal.top];
        Bounds box;
        box.low.x = entry.low.x;
        box.low.y = entry.low.y;
        box.low.z = entry.low.z;
        box.high.x = entry.high.x;
        box.high.y = entry.high.y;
        box.high.z = entry.high.z;

        bool inside = true;
        switch (visitor->query->mode)
        {
        case 0:
            inside = UmbraAABBOverlaps(&box.low.x, visitor->query->data);
            break;
        case 1:
            inside = FUN_14291ebf0(&box.low.x, visitor->query->data);
            break;
        case 2: {
            const float* point = visitor->query->data;
            inside = point[0] >= box.low.x && box.high.x >= point[0] && point[1] >= box.low.y &&
                     box.high.y >= point[1] && point[2] >= box.low.z && box.high.z >= point[2];
            break;
        }
        }
        if (!inside)
        {
            traversal.top--;
            continue;
        }
        if (traversal.stack[traversal.top].info.type == 3)
        {
            int leaf = traversal.stack[traversal.top].node;
            int base = FUN_1428e3630(&traversal, leaf);
            int leafIndex = leaf - base;
            Env* context = visitor->env;
            unsigned* table = context->shared->table;
            int index = FUN_1428e3c60(desc, leafIndex, table);
            if (index >= 0)
            {
                FUN_142911a10(visitor->env, handle, index);
                Host* host = visitor->env->host;
                if (host->inner->hook && (host->flags & 0x10))
                    FUN_142905950(host, desc, index);
                found = true;
            }
        }
        if (traversal.stack[traversal.top].info.type == 3)
        {
            traversal.top--;
        }
        else
        {
            const NodeBounds& nodeBounds = traversal.stack[traversal.top];
            float split;
            if (nodeBounds.node < traversal.tree.splits.count)
                split = reinterpret_cast<const float*>(traversal.tree.splits.base +
                                                       traversal.tree.splits.offset)[nodeBounds.node];
            else
            {
                int axis = nodeBounds.info.type;
                const float* lo = &nodeBounds.low.x;
                const float* hi = &nodeBounds.high.x;
                split = (hi[axis] + lo[axis]) * 0.5f;
            }
            FUN_1428e1da0(&traversal, 3, split, true, traversal.stack[traversal.top].depth,
                          traversal.stack[traversal.top].depth);
        }
    }
    FUN_1429058e0(visitor->env->host->pool, words);
    return found;
}
}   // namespace f4m_142914100

// @f4 0x142914fa0
namespace f4m_142914fa0 {
// src: Reasoned partial layouts. The storage groups cover members outside this query.
template <unsigned WordCount>
struct UnmappedMembers
{
    UnmappedMembers<WordCount / 2> first;
    UnmappedMembers<WordCount - WordCount / 2> second;
};

template <>
struct UnmappedMembers<1>
{
    uint64_t storage;
};

// src: Reasoned from the clipping calls and homogeneous projection.
struct PlaneList
{
    int count;
    int indices[23];
};

struct Transformer
{
    __m128 clipX;
    __m128 clipY;
    __m128 clipZ;
    __m128 clipW;
    UnmappedMembers<96> frustumState;
    __m128 depthCornerMask;
};

// src: Reasoned from the six quantized bounds coordinates.
struct QuantizedPortal
{
    UnmappedMembers<3> portalLink;
    uint16_t minY;
    uint16_t minX;
    uint16_t maxX;
    uint16_t minZ;
    uint16_t maxZ;
    uint16_t maxY;
};

// src: Reasoned from nearby portal culling symbols.
struct PortalCuller
{
    UnmappedMembers<1> queryState;
    Transformer* transformer;
    UnmappedMembers<310> traversalState;
    __m128 boundsOffset;
    __m128 boundsScale;
    __m128 boundsExpansion;
    UnmappedMembers<50> cellState;
    PlaneList clipPlanes;
};

void FUN_1428fbe00(Transformer* transformer, PlaneList& activePlanes,
    const PlaneList& clipPlanes, __m128 minimum, __m128 maximum);
void FUN_1428fbf10(Transformer* transformer, const PlaneList& activePlanes,
    __m128 minimum, __m128 maximum, __m128& clippedMinimum, __m128& clippedMaximum);

// src: Reasoned name for the horizontal reduction used by the projection.
inline __m128 SumComponents(__m128 lanes)
{
    const __m128 x = _mm_shuffle_ps(lanes, lanes, _MM_SHUFFLE(0, 0, 0, 0));
    const __m128 y = _mm_shuffle_ps(lanes, lanes, _MM_SHUFFLE(1, 1, 1, 1));
    const __m128 z = _mm_shuffle_ps(lanes, lanes, _MM_SHUFFLE(2, 2, 2, 2));
    const __m128 w = _mm_shuffle_ps(lanes, lanes, _MM_SHUFFLE(3, 3, 3, 3));
    return _mm_add_ps(_mm_add_ps(_mm_add_ps(y, x), z), w);
}

// src: Reasoned as the nearest depth of a clipped portal.
float FUN_142914fa0(PortalCuller* culler, const QuantizedPortal& portal)
{
    const __m128i quantizedMinimum = _mm_set_epi32(0, portal.minZ, portal.minY, portal.minX);
    const __m128i quantizedMaximum = _mm_set_epi32(0, portal.maxZ, portal.maxY, portal.maxX);

    const __m128 minimumOffset = _mm_sub_ps(culler->boundsOffset, culler->boundsExpansion);
    const __m128 maximumOffset = _mm_add_ps(culler->boundsOffset, culler->boundsExpansion);
    __m128 maximum;
    __m128 minimum = _mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(quantizedMinimum), culler->boundsScale), minimumOffset);
    maximum = _mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(quantizedMaximum), culler->boundsScale), maximumOffset);

    if (culler->clipPlanes.count > 0)
    {
        PlaneList activePlanes;
        FUN_1428fbe00(culler->transformer, activePlanes, culler->clipPlanes, minimum, maximum);
        if (activePlanes.count > 0)
        {
            FUN_1428fbf10(culler->transformer, activePlanes, minimum, maximum, minimum, maximum);
        }
    }

    const Transformer* transformer = culler->transformer;
    const __m128 mask = transformer->depthCornerMask;
    const __m128 corner = _mm_or_ps(_mm_and_ps(mask, maximum), _mm_andnot_ps(mask, minimum));

    __declspec(align(16)) float depth[4];
    depth[0] = 0.0f;
    depth[1] = 0.0f;
    _mm_store_ps(depth, _mm_unpacklo_ps(SumComponents(_mm_mul_ps(transformer->clipZ, corner)),
        SumComponents(_mm_mul_ps(transformer->clipW, corner))));

    return depth[0] <= 0.0f ? 0.0f : depth[0] / depth[1];
}
}   // namespace f4m_142914fa0
