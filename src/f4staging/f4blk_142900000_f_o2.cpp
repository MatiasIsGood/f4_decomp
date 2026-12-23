// src/f4staging/f4blk_142900000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <math.h>
#include <xmmintrin.h>

// @f4 0x14290f280
namespace f4m_14290f280 {
namespace Umbra
{
class Vector3
{
 public:
    float x;
    float y;
    float z;
};

class ImpPath
{
 public:
    struct __declspec(align(16)) Node
    {
        Node(const Vector3& p, int idx, float d) : pos(p), index(idx), distance(d), portal(0), tile(0), flags(0)
        {
        }

        Vector3 pos;
        int index;
        float distance;
        int portal;
        int tile;
        int flags;
    };

    bool pushNode(const Vector3& pos, int index, float distance);

 private:
    Node* m_nodes;
    int m_capacity;
    int m_numNodes;
};

// src: PDB 1.10.155 0x14290f280 (Umbra::ImpPath::pushNode)
bool ImpPath::pushNode(const Vector3& pos, int index, float distance)
{
    Node node(pos, index, distance);
    bool ok = m_numNodes < m_capacity;
    if (ok)
        memcpy(m_nodes + m_numNodes, &node, sizeof(node));
    m_numNodes++;
    return ok;
}
}
}   // namespace f4m_14290f280

// @f4 0x14290f2f0
namespace f4m_14290f2f0 {
namespace Umbra
{
    // src: PDB 1.10.155 (ClusterPathNode is returned through a hidden pointer, so it has a constructor)
    struct ClusterPathNode
    {
        ClusterPathNode() : cluster(0), parent(0) {}
        int cluster;  // src: reasoned (bit index into the reached mask)
        int parent;   // src: reasoned (second word of the path node)
    };

    // src: PDB 1.10.155 Umbra::ConnectTraversal<T>; a binary min-heap of nodes keyed by float cost
    template <class T>
    class ConnectTraversal
    {
    public:
        T removeFirst(float& cost);  // src: PDB 1.10.155

        void* m_query;           // src: reasoned (+0x00)
        void* m_tome;            // src: reasoned (+0x08)
        unsigned int* m_reached; // src: reasoned (+0x10, one bit per cluster)
        int m_capacity;          // src: reasoned (+0x18)
        int m_count;             // src: reasoned (+0x1c)
        float m_keys[2000];      // src: reasoned (+0x20)
        T m_nodes[2000];         // src: reasoned (+0x1f60)
    };

    // src: PDB 1.10.155 ?removeFirst@?$ConnectTraversal@UClusterPathNode@Umbra@@@Umbra@@QEAA?AUClusterPathNode@2@AEAM@Z
    template <class T>
    T ConnectTraversal<T>::removeFirst(float& cost)
    {
        cost = m_keys[0];
        T first = m_nodes[0];

        if (--m_count != 0)
        {
            int count = m_count;  // Q14: count is read back inside the block (sets the register order of the sift loop)
            float lastKey = m_keys[count];
            T lastNode = m_nodes[count];

            float* keys = m_keys;  // Q14: local keys pointer declared next to the loop (sets the register order of the sift loop)
            int hole = 0;
            int child = 1;
            while (child < count)
            {
                if (child + 1 < count && keys[child] >= keys[child + 1])
                    child++;
                if (keys[child] >= lastKey)
                    break;
                keys[hole] = keys[child];
                m_nodes[hole] = m_nodes[child];
                hole = child;
                child = 2 * child + 1;
            }
            keys[hole] = lastKey;
            m_nodes[hole] = lastNode;
        }

        unsigned int* reached = m_reached;  // Q14: local pointer for the bit set (matches the shift-count load order)
        reached[first.cluster >> 5] |= 1 << (first.cluster & 31);
        return first;
    }

    template class ConnectTraversal<ClusterPathNode>;
}
}   // namespace f4m_14290f2f0

// @f4 0x14290f400
namespace f4m_14290f400 {
struct HeapItem
{
    int32_t first;
    int32_t second;
};

class MinHeap
{
public:
    void FUN_14290f400();

    int32_t m_count;
    float m_keys[2000];
    HeapItem m_values[2000];
};

void MinHeap::FUN_14290f400()
{
    if (--m_count == 0)
    {
        return;
    }

    int32_t lastIndex = m_count;
    float* keys = m_keys;
    HeapItem* values = m_values;
    float lastKey = keys[lastIndex];
    HeapItem lastValue = values[lastIndex];
    int32_t holeIndex = 0;

    for (int32_t childIndex = 1; childIndex < lastIndex; childIndex = childIndex * 2 + 1)
    {
        if (childIndex + 1 < lastIndex && keys[childIndex] >= keys[childIndex + 1])
        {
            ++childIndex;
        }
        if (keys[childIndex] >= lastKey)
        {
            break;
        }
        keys[holeIndex] = keys[childIndex];
        values[holeIndex] = values[childIndex];
        holeIndex = childIndex;
    }

    keys[holeIndex] = lastKey;
    values[holeIndex] = lastValue;
}
}   // namespace f4m_14290f400

// @f4 0x14290f4e0
namespace f4m_14290f4e0 {
struct FreeListOwner {
    uint8_t unk0000[0x5EC8];
    uint16_t* links;
    uint8_t unk5ED0[2];
    uint16_t head;
};

void FUN_14290f4e0(FreeListOwner* owner)
{
    uint16_t current = owner->head;
    uint16_t next = owner->links[current];

    if (next != 0xFFFF) {
        do {
            uint16_t link = owner->links[next];
            owner->links[next] = current;
            current = next;
            next = link;
        } while (next != 0xFFFF);
    }

    owner->links[owner->head] = 0xFFFF;
}
}   // namespace f4m_14290f4e0

// @f4 0x14290f550
namespace f4m_14290f550 {
// Sets bit index in the bit array.
void FUN_14290f550(uint32_t* bits, int32_t index)
{
    bits[index >> 5] |= 1 << (index & 0x1F);
}
}   // namespace f4m_14290f550

// @f4 0x14290f570
namespace f4m_14290f570 {
struct TrianglePoint
{
    float x, y, z;

    TrianglePoint(float px, float py, float pz) : x(px), y(py), z(pz) {}

    TrianglePoint operator-(const TrianglePoint& rhs) const
    {
        return TrianglePoint(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    float dot(const TrianglePoint& rhs) const
    {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
};

float FUN_14290f570(const TrianglePoint& point, const TrianglePoint& origin,
                    const TrianglePoint& vertex1, const TrianglePoint& vertex2)
{
    const TrianglePoint offset = origin - point;
    const TrianglePoint edge0 = vertex1 - origin;
    const TrianglePoint edge1 = vertex2 - origin;
    const float edge0Sq = edge0.dot(edge0);
    const float edgeDot = edge0.dot(edge1);
    const float edge1Sq = edge1.dot(edge1);
    const float offset0 = edge0.dot(offset);
    const float offset1 = edge1.dot(offset);
    const float offsetSq = offset.dot(offset);
    const float det = fabsf(edge0Sq * edge1Sq - edgeDot * edgeDot);
    float s = edgeDot * offset1 - edge1Sq * offset0;
    float t = edgeDot * offset0 - edge0Sq * offset1;
    // A nearly degenerate triangle has no usable barycentric basis.
    if (det < 0.0001f)
        return FLT_MAX;

    float distanceSq;
    if (s + t <= det) {
        if (s < 0.0f) {
            if (t < 0.0f) {
                if (offset0 < 0.0f) {
                    if (-offset0 >= edge0Sq)
                        distanceSq = edge0Sq + 2.0f * offset0 + offsetSq;
                    else {
                        s = -offset0 / edge0Sq;
                        distanceSq = offset0 * s + offsetSq;
                    }
                } else if (offset1 >= 0.0f) {
                    distanceSq = offsetSq;
                } else if (-offset1 >= edge1Sq) {
                    distanceSq = edge1Sq + 2.0f * offset1 + offsetSq;
                } else {
                    t = -offset1 / edge1Sq;
                    distanceSq = offset1 * t + offsetSq;
                }
            } else if (offset1 >= 0.0f) {
                distanceSq = offsetSq;
            } else if (-offset1 >= edge1Sq) {
                distanceSq = edge1Sq + 2.0f * offset1 + offsetSq;
            } else {
                t = -offset1 / edge1Sq;
                distanceSq = offset1 * t + offsetSq;
            }
        } else if (t < 0.0f) {
            if (offset0 >= 0.0f)
                distanceSq = offsetSq;
            else if (-offset0 >= edge0Sq)
                distanceSq = edge0Sq + 2.0f * offset0 + offsetSq;
            else {
                s = -offset0 / edge0Sq;
                distanceSq = offset0 * s + offsetSq;
            }
        } else {
            const float invDet = 1.0f / det;
            s *= invDet;
            t *= invDet;
            distanceSq = s * (edge0Sq * s + edgeDot * t + 2.0f * offset0)
                       + t * (edgeDot * s + edge1Sq * t + 2.0f * offset1) + offsetSq;
        }
    } else if (s < 0.0f) {
        const float start = edgeDot + offset0;
        const float end = edge1Sq + offset1;
        if (end > start) {
            const float num = end - start;
            const float denom = edge0Sq - 2.0f * edgeDot + edge1Sq;
            if (num >= denom)
                distanceSq = edge0Sq + 2.0f * offset0 + offsetSq;
            else {
                s = num / denom;
                t = 1.0f - s;
                distanceSq = s * (edge0Sq * s + edgeDot * t + 2.0f * offset0)
                           + t * (edgeDot * s + edge1Sq * t + 2.0f * offset1) + offsetSq;
            }
        } else if (end <= 0.0f) {
            distanceSq = edge1Sq + 2.0f * offset1 + offsetSq;
        } else if (offset1 >= 0.0f) {
            distanceSq = offsetSq;
        } else {
            t = -offset1 / edge1Sq;
            distanceSq = offset1 * t + offsetSq;
        }
    } else if (t < 0.0f) {
        const float start = edgeDot + offset1;
        const float end = edge0Sq + offset0;
        if (end > start) {
            const float num = end - start;
            const float denom = edge0Sq - 2.0f * edgeDot + edge1Sq;
            if (num >= denom)
                distanceSq = edge1Sq + 2.0f * offset1 + offsetSq;
            else {
                t = num / denom;
                s = 1.0f - t;
                distanceSq = s * (edge0Sq * s + edgeDot * t + 2.0f * offset0)
                           + t * (edgeDot * s + edge1Sq * t + 2.0f * offset1) + offsetSq;
            }
        } else if (end <= 0.0f) {
            distanceSq = edge0Sq + 2.0f * offset0 + offsetSq;
        } else if (offset0 >= 0.0f) {
            distanceSq = offsetSq;
        } else {
            s = -offset0 / edge0Sq;
            distanceSq = offset0 * s + offsetSq;
        }
    } else {
        const float num = edge1Sq + offset1 - edgeDot - offset0;
        if (num <= 0.0f)
            distanceSq = edge1Sq + 2.0f * offset1 + offsetSq;
        else {
            const float denom = edge0Sq - 2.0f * edgeDot + edge1Sq;
            if (num >= denom)
                distanceSq = edge0Sq + 2.0f * offset0 + offsetSq;
            else {
                s = num / denom;
                t = 1.0f - s;
                distanceSq = s * (edge0Sq * s + edgeDot * t + 2.0f * offset0)
                           + t * (edgeDot * s + edge1Sq * t + 2.0f * offset1) + offsetSq;
            }
        }
    }
    return fabsf(distanceSq);
}
}   // namespace f4m_14290f570

// @f4 0x14290fb80
namespace f4m_14290fb80 {
// The count bits starting at bit index of the word array (the field may span two words).
uint32_t FUN_14290fb80(const uint32_t* words, int index, uint32_t count)
{
    uint32_t word = index >> 5;
    uint32_t shift = index & 0x1F;
    return ((~((1 << (0x1F - shift)) - 1) & (words[word + 1] << (0x20 - shift))) | (words[word] >> shift)) & ((1 << count) - 1);
}
}   // namespace f4m_14290fb80

// @f4 0x14290fc00
namespace f4m_14290fc00 {
// FUN_14290fc00: pushes a node into a min-heap keyed by priority. A node already in the heap
// (tracked in a bitset) gets its priority updated instead. Returns true.

struct HeapNode
{
    int id;
    int extra;
};

struct NodeHeap
{
    bool FUN_14290bcd0(float* a_priority, HeapNode* a_node);

    int count;
    float priorities[0x7d0];
    HeapNode nodes[0x7d0];
};

struct OpenSet
{
    bool FUN_14290fc00(HeapNode a_node, float a_priority);

    void* unk00;
    unsigned int* members;
    unsigned char pad10[0xc];
    NodeHeap heap;
};

bool OpenSet::FUN_14290fc00(HeapNode a_node, float a_priority)
{
    long long word = a_node.id >> 5;
    unsigned int mask = 1u << (a_node.id & 0x1f);
    if (members[word] & mask) {
        return heap.FUN_14290bcd0(&a_priority, &a_node);
    }
    int index = heap.count++;
    while (index > 0) {
        int parent = ((index + 1) >> 1) - 1;
        float parentPriority = heap.priorities[parent];
        if (a_priority >= parentPriority) {
            break;
        }
        heap.priorities[index] = parentPriority;
        heap.nodes[index] = heap.nodes[parent];
        index = parent;
    }
    heap.priorities[index] = a_priority;
    heap.nodes[index] = a_node;
    members[word] |= mask;
    return true;
}
}   // namespace f4m_14290fc00

// @f4 0x14290fd40
namespace f4m_14290fd40 {
// src: PDB 1.10.155 ??$init@VStartCellFinder@Umbra@@@TileTraverseTree@Umbra@@QEAA_NAEBVTransformer@1@AEBVIntersectFilter@1@VStartCellFinder@1@M@Z
// Class and callee names from the symbol map; member layouts are stand-ins built from the uses here.

bool UmbraAABBOverlaps(const float* a, const float* b);

class UmbraQueryRunner
{
public:
    bool QueryKDTree(unsigned int tile, unsigned int node);
};

namespace Umbra
{
    typedef __m128 SIMDRegister;

    class Vector3
    {
    public:
        Vector3() {}
        Vector3(float x, float y, float z) { v[0] = x; v[1] = y; v[2] = z; }
        Vector3(const Vector3& o) { v[0] = o.v[0]; v[1] = o.v[1]; v[2] = o.v[2]; }

        void set(const Vector3& o) { v[0] = o.v[0]; v[1] = o.v[1]; v[2] = o.v[2]; }

        float& operator[](int i) { return v[i]; }
        const float& operator[](int i) const { return v[i]; }

        float v[3];
    };

    union Vector4
    {
        Vector4(const Vector3& xyz, float aw) { f.x = xyz[0]; f.y = xyz[1]; f.z = xyz[2]; f.w = aw; }

        SIMDRegister simd;
        struct
        {
            float x;
            float y;
            float z;
            float w;
        } f;
    };

    class AABB
    {
    public:
        AABB() : mn(0.0f, 0.0f, 0.0f), mx(0.0f, 0.0f, 0.0f) {}
        AABB(const AABB& o) : mn(o.mn) { mx = o.mx; }

        Vector3 mn;
        Vector3 mx;
    };

    struct Quad
    {
        Vector3 corners[4];
    };

    bool intersect(const AABB& box, const Quad& quad);

    class IntersectFilter
    {
    public:
        enum Type
        {
            OVERLAP_AABB = 0,
            OVERLAP_QUAD = 1,
            CONTAINS_POINT = 2
        };

        union
        {
            const float* aabb;
            const Quad* quad;
            const Vector3* point;
        };
        int type;
    };

    inline SIMDRegister SIMDSelect(SIMDRegister a, SIMDRegister b, SIMDRegister mask)
    {
        return _mm_or_ps(_mm_andnot_ps(mask, a), _mm_and_ps(mask, b));
    }

    inline SIMDRegister SIMDDot4(const SIMDRegister& a, const SIMDRegister& b)
    {
        SIMDRegister m = _mm_mul_ps(a, b);
        SIMDRegister sum = _mm_add_ps(_mm_shuffle_ps(m, m, 0x00), _mm_shuffle_ps(m, m, 0x55));
        sum = _mm_add_ps(sum, _mm_shuffle_ps(m, m, 0xaa));
        return _mm_add_ps(sum, _mm_shuffle_ps(m, m, 0xff));
    }

    class Transformer
    {
    public:
        SIMDRegister unknown000, unknown010, unknown020, unknown030, unknown040, unknown050, unknown060, unknown070;
        SIMDRegister unknown080, unknown090, unknown0a0, unknown0b0, unknown0c0, unknown0d0, unknown0e0, unknown0f0;
        SIMDRegister unknown100, unknown110, unknown120, unknown130, unknown140, unknown150, unknown160, unknown170;
        SIMDRegister unknown180, unknown190, unknown1a0, unknown1b0, unknown1c0, unknown1d0, unknown1e0;
        SIMDRegister frustumPlanes[5];
        SIMDRegister unknown240, unknown250, unknown260, unknown270, unknown280, unknown290, unknown2a0, unknown2b0;
        SIMDRegister unknown2c0, unknown2d0, unknown2e0, unknown2f0, unknown300, unknown310, unknown320, unknown330;
        SIMDRegister planeSelectMasks[6];
        SIMDRegister unknown3a0, unknown3b0, unknown3c0, unknown3d0, unknown3e0, unknown3f0, unknown400, unknown410;
        SIMDRegister unknown420, unknown430, unknown440, unknown450, unknown460, unknown470, unknown480, unknown490;
        Vector3 cameraPos;
        uint32_t unknown4ac;
        SIMDRegister unknown4b0;
        SIMDRegister boundsExpand;
        SIMDRegister unknown4d0, unknown4e0, unknown4f0, unknown500, unknown510, unknown520, unknown530, unknown540;
        SIMDRegister nearPlane;
    };

    class ImpTile
    {
    public:
        uint64_t unknown00, unknown08, unknown10, unknown18, unknown20, unknown28;
        float expand;
    };

    class DataArray
    {
    public:
        DataArray(const void* b, uint32_t o, int e, int c) : base(b), offset(o), elementSize(e), count(c) {}

        bool isEmpty() const { return offset == 0; }
        const void* getPtr(size_t byteOffset) const
        {
            return static_cast<const unsigned char*>(base) + byteOffset;
        }

        const void* base;
        uint32_t offset;
        int elementSize;
        int count;
    };

    struct ImpTome
    {
        DataArray getNodeDistances() const
        {
            return DataArray(this, nodeDistanceOffset, sizeof(float), treeBits >> 5);
        }

        uint32_t unknown00, unknown04, unknown08, unknown0c, unknown10;
        AABB bounds;
        uint32_t treeBits;
        uint32_t unknown30, unknown34, unknown38, unknown3c, unknown40, unknown44, unknown48, unknown4c;
        uint32_t unknown50, unknown54, unknown58, unknown5c, unknown60, unknown64, unknown68, unknown6c;
        uint32_t unknown70, unknown74, unknown78, unknown7c, unknown80, unknown84, unknown88, unknown8c;
        uint32_t unknown90, unknown94, unknown98;
        uint32_t nodeDistanceOffset;
    };

    class ArrayMapper;

    inline void setChildLink(uint16_t& node, int child)
    {
        node = (uint16_t)child | 0x8000;
    }

    inline void markFound(uint16_t& node)
    {
        node |= 0x4000;
    }

    inline float computeDist(const Vector3& p, const Vector3& mnv, const Vector3& mxv)
    {
        float distSqr = 0.0f;
        for (int axis = 0; axis < 3; axis++)
        {
            float delta = (p[axis] > mxv[axis]) ? (p[axis] - mxv[axis]) : ((p[axis] < mnv[axis]) ? (mnv[axis] - p[axis]) : 0.0f);
            distSqr += delta * delta;
        }
        return sqrtf(distSqr);
    }

    inline void setBit(uint32_t* bits, int index)
    {
        bits[index >> 5] |= 1u << (index & 31);
    }

    struct TileContentInfo
    {
        uint64_t unknown00, unknown08, unknown10, unknown18, unknown20, unknown28;
        bool wideCounts;
    };

    struct QueryState
    {
        bool nodeHasContent(int index) const;

        const ImpTome* tome;
        const TileContentInfo* contentInfo;
        ArrayMapper* contentCounts;
    };

    struct MappingStack
    {
        uint32_t unknown00;
        uint32_t depth;
    };

    struct MappingScope
    {
        MappingScope(MappingStack& mappingStack) : stack(&mappingStack)
        {
            const uint32_t previousDepth = mappingStack.depth;
            mappingStack.depth = previousDepth + 1;
            depth = previousDepth;
        }

        ~MappingScope();

        MappingStack* stack;
        uint32_t depth;
        uint32_t unknown0c;
    };

    class TileTraverseTree;

    struct QueryContext
    {
        QueryState* state;
        uint64_t workStorage;
        uint64_t unknown010, unknown018, unknown020, unknown028;
        uint64_t unknown030, unknown038, unknown040, unknown048;
        MappingStack mappings;

    private:
        friend class TileTraverseTree;
        const ImpTile* mapTile(int tile);
    };

    class ArrayMapper
    {
    public:
        ArrayMapper(QueryContext* context, const DataArray& array, size_t capacity)
            : workStorage(&context->workStorage), mapping(context->mappings)
        {
            const size_t offset = array.offset;
            FUN_142904c20(array.elementSize, capacity);
            const void* ptr = array.isEmpty() ? 0 : array.getPtr(offset);
            size = array.count;
            data = ptr;
        }

        ~ArrayMapper();

        intptr_t byteOffset(const int& index) const
        {
            return (intptr_t)elementSize * index;
        }

        template <class T> T get(int index) const
        {
            return *(const T*)((const unsigned char*)data + byteOffset(index));
        }

    private:
        void FUN_142904c20(size_t elementSize, size_t capacity);

        void* workStorage;
        const void* data;
        uint64_t unknown10;
        MappingScope mapping;
        int elementSize;
        uint32_t unknown2c, unknown30;
        int size;
    };

    inline bool QueryState::nodeHasContent(int index) const
    {
        if (contentInfo && contentInfo->wideCounts)
            return contentCounts->get<uint64_t>(index) != 0;
        return contentCounts->get<uint32_t>(index) != 0;
    }

    class KDTree
    {
    public:
        int getNumSplitValues() const { return splitValues.count; }
        float getSplitValue(int index) const
        {
            const float* values = (const float*)(splitValues.offset + (const unsigned char*)splitValues.base);
            return values[index];
        }

        uint64_t unknown00, unknown08, unknown10;
        DataArray splitValues;
    };

    enum KDTraverseEntry
    {
        KDTRAVERSE_BOTH = 3
    };

    template <class T> class KDTraverseStack
    {
    public:
        struct Entry
        {
            Vector3 mn;
            int index;
            Vector3 mx;
            uint8_t depth;
            uint8_t axis;
            uint8_t unknown1e, unknown1f;
            int unknown20;
            T userData;
        };

        // ?init@KDTraverseStack (out of line in the game)
        void FUN_142915920(const KDTree& tree, const AABB& bounds);
        // ?pushChildren@KDTraverseStack (out of line in the game)
        void FUN_1429106a0(KDTraverseEntry entries, float split, bool leftFirst, T left, T right);

        bool isEmpty() const { return top == -1; }
        Entry& getTop() { return stack[top]; }
        void pop() { top--; }

        uint64_t unknown00, unknown08, unknown10, unknown18, unknown20, unknown28;
        int top;
        Entry stack[40];
    };

    inline float getSplitValue(const KDTree& tree, const KDTraverseStack<int>::Entry& e)
    {
        if (e.index < tree.getNumSplitValues())
            return tree.getSplitValue(e.index);
        return (e.mx[e.axis] + e.mn[e.axis]) * 0.5f;
    }

    class PortalCuller;

    class StartCellFinder : public UmbraQueryRunner
    {
    public:
        PortalCuller* culler;
        const IntersectFilter* filter;
        int value;
    };

    class TileTraverseTree
    {
    public:
        struct PendingNode
        {
            PendingNode(uint16_t n, uint16_t c) : node(n), childrenLeft(c) {}

            uint16_t node;
            uint16_t childrenLeft;
        };

        template <class T>
        bool init(const Transformer& transformer, const IntersectFilter& filter, T finder, float lodScale);

        int allocNode()
        {
            int node = m_numNodes;
            m_numNodes = node + 1;
            m_nodes[node] = 0;
            return node;
        }

        QueryContext* m_query;
        uint64_t unknown008, unknown010;
        uint32_t* m_visitedTiles;
        KDTree m_tree;
        uint16_t* m_nodes;
        int m_maxNodes;
        int m_numNodes;
        KDTraverseStack<int> m_stack;
        PendingNode m_pending[40];
        int m_numPending;
        int unknown77c;
    };

    template <class T>
    bool TileTraverseTree::init(const Transformer& transformer, const IntersectFilter& filter, T finder, float lodScale)
    {
        m_numNodes = 1;
        {
            AABB rootBounds = m_query->state->tome->bounds;
            m_stack.FUN_142915920(m_tree, rootBounds);
        }
        m_stack.getTop().userData = allocNode();
        m_numPending = 0;
        unknown77c = -1;

        const ImpTome* tome = m_query->state->tome;
        ArrayMapper nodeDistances(m_query, tome->getNodeDistances(), 512);

        while (!m_stack.isEmpty() && m_numNodes < m_maxNodes)
        {
            int node = m_stack.getTop().userData;
            bool isLeaf = m_stack.getTop().axis == 3;

            AABB box;
            box.mn.set(m_stack.getTop().mn);
            box.mx.set(m_stack.getTop().mx);

            bool inside;
            switch (filter.type)
            {
            case IntersectFilter::OVERLAP_AABB:
                inside = UmbraAABBOverlaps(box.mn.v, filter.aabb);
                break;
            case IntersectFilter::OVERLAP_QUAD:
                inside = intersect(box, *filter.quad);
                break;
            case IntersectFilter::CONTAINS_POINT:
            {
                const Vector3& p = *filter.point;
                inside = p[0] >= box.mn[0] && p[0] <= box.mx[0] &&
                         p[1] >= box.mn[1] && p[1] <= box.mx[1] &&
                         p[2] >= box.mn[2] && p[2] <= box.mx[2];
                break;
            }
            default:
                inside = true;
                break;
            }

            bool hasContent = isLeaf || m_query->state->nodeHasContent(m_stack.getTop().index);

            if (isLeaf && inside)
            {
                if (finder.QueryKDTree(m_stack.getTop().index, node))
                {
                    for (int i = m_numPending; i != 0;)
                    {
                        i--;
                        if (m_nodes[m_pending[i].node] & 0x7fff)
                            break;
                        markFound(m_nodes[m_pending[i].node]);
                    }
                }
                else
                    inside = false;
            }

            bool visible = true;
            if (!inside && hasContent)
            {
                const ImpTile* tile = m_query->mapTile(m_stack.getTop().index);
                float e = tile->expand;
                SIMDRegister expand = _mm_setr_ps(e, e, e, 0.0f);
                expand = _mm_add_ps(expand, transformer.boundsExpand);
                Vector4 mn4(m_stack.getTop().mn, 1.0f);
                SIMDRegister mn = _mm_sub_ps(mn4.simd, expand);
                Vector4 mx4(m_stack.getTop().mx, 1.0f);
                SIMDRegister mx = _mm_add_ps(mx4.simd, expand);

                SIMDRegister d = SIMDDot4(transformer.nearPlane, SIMDSelect(mn, mx, transformer.planeSelectMasks[0]));
                d = _mm_min_ps(d, SIMDDot4(transformer.frustumPlanes[0], SIMDSelect(mn, mx, transformer.planeSelectMasks[1])));
                d = _mm_min_ps(d, SIMDDot4(transformer.frustumPlanes[1], SIMDSelect(mn, mx, transformer.planeSelectMasks[2])));
                d = _mm_min_ps(d, SIMDDot4(transformer.frustumPlanes[2], SIMDSelect(mn, mx, transformer.planeSelectMasks[3])));
                d = _mm_min_ps(d, SIMDDot4(transformer.frustumPlanes[3], SIMDSelect(mn, mx, transformer.planeSelectMasks[4])));
                d = _mm_min_ps(d, SIMDDot4(transformer.frustumPlanes[4], SIMDSelect(mn, mx, transformer.planeSelectMasks[5])));
                visible = _mm_movemask_ps(_mm_cmplt_ps(d, _mm_setzero_ps())) == 0;
            }

            bool split = false;
            if (visible)
            {
                split = !isLeaf;
                if (!inside && !isLeaf && hasContent && lodScale > 0.0f)
                {
                    Vector3 mnv = m_stack.getTop().mn;
                    Vector3 mxv = m_stack.getTop().mx;
                    float dist = computeDist(transformer.cameraPos, mnv, mxv);
                    if (dist > nodeDistances.get<float>(m_stack.getTop().index) * lodScale)
                        split = false;
                }

                if (!split)
                    setBit(m_visitedTiles, m_stack.getTop().index);
            }

            if (!split)
            {
                m_stack.pop();
                while (m_numPending != 0)
                {
                    if (--m_pending[m_numPending - 1].childrenLeft != 0)
                        break;
                    m_numPending--;
                }
                continue;
            }

            int left = allocNode();
            allocNode();
            setChildLink(m_nodes[node], left);
            const KDTraverseStack<int>::Entry& top = m_stack.getTop();
            float splitValue = getSplitValue(m_tree, top);
            m_stack.FUN_1429106a0(KDTRAVERSE_BOTH, splitValue, true, left, left + 1);
            m_pending[m_numPending] = PendingNode((uint16_t)node, 2);
            m_numPending++;
        }

        if (m_nodes[1] & 0x7fff)
        {
            AABB rootBounds = m_query->state->tome->bounds;
            m_stack.FUN_142915920(m_tree, rootBounds);
            m_stack.getTop().userData = 1;
        }
        return m_numNodes < m_maxNodes;
    }

    template bool TileTraverseTree::init<StartCellFinder>(const Transformer&, const IntersectFilter&, StartCellFinder, float);
}
}   // namespace f4m_14290fd40
