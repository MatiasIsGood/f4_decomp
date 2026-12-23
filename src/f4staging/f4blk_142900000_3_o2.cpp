// src/f4staging/f4blk_142900000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x142903100
namespace f4m_142903100 {
struct FUN_142903100_VirtualTable
{
    void* unk00;
    void* unk08;
};

struct FUN_142903100_Object
{
    void* unk00;
};

extern "C" void FUN_142903100_VirtualMethod(void* rdx);

extern "C" void FUN_142903100(void* rcx)
{
    void* obj = *(void**)rcx;
    void* target = *(void**)((uint8_t*)obj + 0x40);

    if (target != nullptr)
    {
        FUN_142903100_VirtualTable* vtable = (FUN_142903100_VirtualTable*)*(void**)target;
        void* method_ptr = vtable->unk08;
        ((void (*)(void*))method_ptr)(target);
    }
}
}   // namespace f4m_142903100

// @f4 0x142903120
namespace f4m_142903120 {
class Listener_142903120 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Notify();  // slot 2
};
struct Owner_142903120 {
    char pad00[0x40];
    Listener_142903120* listener;  // 40
};

// Calls slot 2 of the owner's listener (+0x40), if any.
void FUN_142903120(Owner_142903120** holder)
{
    Listener_142903120* listener = (*holder)->listener;
    if (listener) {
        listener->Notify();
    }
}
}   // namespace f4m_142903120

// @f4 0x142903140
namespace f4m_142903140 {
class FUN_142903140_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();    virtual void Handle(void* a, void* b, void* c, void* d); // 0x20
};

struct FUN_142903140_Data
{
    uint8_t                unk00[0x40];
    FUN_142903140_Target* target; // 0x40
};

// Reasoned: forwards to the target of the referenced data, if any.
struct FUN_142903140_Ref
{
    FUN_142903140_Data* data;
    void FUN_142903140(void* a, void* b, void* c, void* d);
};

void FUN_142903140_Ref::FUN_142903140(void* a, void* b, void* c, void* d)
{
    if (FUN_142903140_Target* t = data->target)
        t->Handle(a, b, c, d);
}
}   // namespace f4m_142903140

// @f4 0x142903160
namespace f4m_142903160 {
struct SpherePoint {
  float x, y, z;
  SpherePoint(float x, float y, float z) : x(x), y(y), z(z) {}
  SpherePoint operator*(float scale) const {
    return SpherePoint(x * scale, y * scale, z * scale);
  }
  SpherePoint operator+(const SpherePoint &p) const {
    return SpherePoint(x + p.x, y + p.y, z + p.z);
  }
};
struct DebugColor;
struct LineRenderer {
  virtual ~LineRenderer();
  virtual void DrawLine(const SpherePoint &, const SpherePoint &,
                        const DebugColor &) = 0;
};
struct DebugScene {
  void *services[8];
  LineRenderer *renderer;
};
struct SphereDisplay {
  DebugScene *scene;
  void Edge(const SpherePoint &a, const SpherePoint &b,
            const DebugColor &color) {
    if (scene->renderer)
      scene->renderer->DrawLine(a, b, color);
  }
};

// src: sixteen latitude bands and thirty-two longitude segments
void FUN_142903160(SphereDisplay *display, const SpherePoint &center,
                   float radius, const DebugColor &color) {
  const float step = 3.14159265358979323846f / 16.0f;
  for (int i = 0; i < 32; ++i) {
    float lon = i * step;
    float nextLon = (i + 1) * step;

    for (int j = 0; j < 16; ++j) {
      float lat = j * step;
      float nextLat = (j + 1) * step;
      SpherePoint a =
          SpherePoint(cosf(lon) * sinf(lat), sinf(lon) * sinf(lat), cosf(lat)) *
              radius +
          center;
      SpherePoint b = SpherePoint(cosf(nextLon) * sinf(lat),
                                  sinf(nextLon) * sinf(lat), cosf(lat)) *
                          radius +
                      center;
      SpherePoint c =
          SpherePoint(cosf(nextLon) * sinf(nextLat),
                      sinf(nextLon) * sinf(nextLat), cosf(nextLat)) *
              radius +
          center;
      SpherePoint d = SpherePoint(cosf(lon) * sinf(nextLat),
                                  sinf(lon) * sinf(nextLat), cosf(nextLat)) *
                          radius +
                      center;
      display->Edge(a, b, color);
      display->Edge(b, c, color);
      display->Edge(c, d, color);
      display->Edge(d, a, color);
    }
  }
}
}   // namespace f4m_142903160

// @f4 0x142903470
namespace f4m_142903470 {
uint64_t FUN_142936d38(uint64_t, uint32_t, uint64_t, uint64_t);

uint64_t FUN_142903470(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t result;
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    const uint64_t value211 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (!(((arg2 + 0xf & 0xfffffffffffffff0ULL) + value61) <= value211)) {
        result = static_cast<uint64_t>(0);
    } else {
        *reinterpret_cast<uint64_t*>(arg1 + 0x20) = ((arg2 + 0xf & 0xfffffffffffffff0ULL) + value61);
        if (!(value61 == 0)) {
            if (!(static_cast<uint8_t>(arg3) == 0)) {
                FUN_142936d38(value61, 0, arg2, ((arg2 + 0xf & 0xfffffffffffffff0ULL) + value61));
            }
        }
        result = value61;
    }
    return result;
}
}   // namespace f4m_142903470

// @f4 0x1429034c0
namespace f4m_1429034c0 {
namespace Umbra
{
class StackAlloc
{
 public:
    void* allocate(size_t size, const char* info);

 private:
    StackAlloc* m_parent;
    char* m_base;
    char* m_end;
    char* m_top;
    size_t m_size;
};

// src: PDB 1.10.155 0x1429034c0 (Umbra::StackAlloc::allocate)
void* StackAlloc::allocate(size_t size, const char* info)
{
    size = (size + 15) & ~(size_t)15;
    if (m_top + size > m_end)
        return 0;
    char* memory = m_top;
    m_top += size;
    return memory;
}
}
}   // namespace f4m_1429034c0

// @f4 0x1429034e0
namespace f4m_1429034e0 {
struct Arena_1429034e0 {
    char pad00[8];
    char* top;  // 08
};

// Takes size + 0x20 bytes from the arena and returns the block past its 16-byte header.
void* FUN_1429034e0(Arena_1429034e0* arena, size_t size)
{
    char* block = arena->top;
    arena->top = block + (size + 0x20);
    return block + 0x10;
}
}   // namespace f4m_1429034e0

// @f4 0x1429035b0
namespace f4m_1429035b0 {
// One node of a binary tree: each side is either a leaf value or the index of a child node.
struct TreeNode
{
    bool IsLeftLeaf() const { return ((uiFlags >> 31) & 1) != 0; }
    bool IsRightLeaf() const { return ((uiFlags >> 30) & 1) != 0; }

    uint32_t GetLeft() const { return uiChildren >> 16; }
    uint32_t GetRight() const { return uiChildren & 0xffff; }

    uint32_t uiFlags;
    uint32_t uiChildren;
};

struct TreeData
{
    uint64_t uiHeader[8];
    uint32_t uiNodeOffset;

    const TreeNode* GetNodes() const
    {
        return reinterpret_cast<const TreeNode*>(reinterpret_cast<const uint8_t*>(this) + uiNodeOffset);
    }
};

struct TreeOwner
{
    bool FUN_1429035b0(int aiNode, uint32_t auiValue);

    uint64_t uiOwnerData[0xd1];
    TreeData* pTree;
};

// Returns whether the value is a leaf somewhere below the node.
bool TreeOwner::FUN_1429035b0(int aiNode, uint32_t auiValue)
{
    TreeNode kNode = pTree->GetNodes()[aiNode];
    bool bFound = false;
    if (kNode.IsLeftLeaf())
    {
        if (kNode.GetLeft() == auiValue)
            bFound = true;
    }
    else if (FUN_1429035b0(kNode.GetLeft(), auiValue))
    {
        bFound = true;
    }

    if (!bFound)
    {
        if (kNode.IsRightLeaf())
        {
            if (kNode.GetRight() == auiValue)
                bFound = true;
        }
        else if (FUN_1429035b0(kNode.GetRight(), auiValue))
        {
            bFound = true;
        }
    }
    return bFound;
}
}   // namespace f4m_1429035b0

// @f4 0x1429036e0
namespace f4m_1429036e0 {
namespace Umbra {

// StackAlloc: a stack (last in, first out) allocator over one buffer.
class StackAlloc {
public:
    void deallocate(void* block);  // src: modding community (Buffout 4 PDB)

private:
    void* buffer;
    void* end;
    void* reserved10;
    void* top;  // 0x18: the next free byte
};

// Frees a block and everything allocated after it, by moving the top back to it.
void StackAlloc::deallocate(void* block)
{
    if (block) {
        top = block;
    }
}

}  // namespace Umbra
}   // namespace f4m_1429036e0

// @f4 0x1429036f0
namespace f4m_1429036f0 {
struct Object_1429036f0 {
    char pad00[8];
    char* header;  // 08
};

// Stores the block header 16 bytes before data, unless that is null.
void FUN_1429036f0(Object_1429036f0* object, char* data)
{
    char* header = data - 0x10;
    if (header) {
        object->header = header;
    }
}
}   // namespace f4m_1429036f0

// @f4 0x142903830
namespace f4m_142903830 {
// The import thunk that forwards to memcpy.
void* FUN_142936d44(void* destination, const void* source, size_t count);

namespace Umbra
{
// ArrayMapper // src: PDB 1.10.155
struct ArrayMapper
{
    char padding00[8];          // 0x00
    void* destination;          // 0x08
    void* source;               // 0x10
    char padding18[0x10];       // 0x18
    unsigned int elementSize;   // 0x28
    unsigned int itemsPerPage;  // 0x2c
    unsigned int currentIndex;  // 0x30
    unsigned int pageCount;     // 0x34

    void* fetch(int pageIndex); // src: PDB 1.10.155
};
} // namespace Umbra

// Copies one page of mapped elements into the destination buffer and records the page index.
// Umbra::ArrayMapper::fetch(int) // src: PDB 1.10.155
void* Umbra::ArrayMapper::fetch(int pageIndex)
{
    unsigned int bufferCapacity = (pageCount * elementSize + 15u) & 0xFFFFFFF0u;
    unsigned int pageBytes = itemsPerPage * elementSize;
    unsigned int sourceOffset = pageBytes * pageIndex;
    unsigned int capacityLimit = bufferCapacity;
    unsigned int pageEnd = sourceOffset + pageBytes;
    const unsigned int& copyLimit = (capacityLimit <= pageEnd) ? capacityLimit : pageEnd;
    unsigned int copyCount = copyLimit - sourceOffset;
    void* copiedData = FUN_142936d44(destination, static_cast<const char*>(source) + sourceOffset, copyCount);
    currentIndex = pageIndex;
    return copiedData;
}
}   // namespace f4m_142903830

// @f4 0x1429038b0
namespace f4m_1429038b0 {
struct Point_1429038b0
{
    float x;
    float y;
    float z;
};

struct Container_1429038b0
{
    Point_1429038b0* points;
};

struct BoundsRecord_1429038b0
{
    float minX;
    float minY;
    float minZ;
    uint8_t pad0c[4];
    float maxX;
    float maxY;
    float maxZ;
    uint8_t pad1c[8];
    uint32_t mask;
};

struct Data_1429038b0
{
    uint8_t pad00[0x30];
    int32_t currentIndex;
    BoundsRecord_1429038b0 records[1];
};

struct Holder_1429038b0
{
    Data_1429038b0* data;
};

bool FUN_1429038b0(Container_1429038b0* container, Holder_1429038b0* holder, uint32_t mask)
{
    Data_1429038b0* data = holder->data;
    uint32_t result = 0;

    int32_t recordIndex = data->currentIndex;
    int64_t recordOffset = (int64_t)recordIndex + (int64_t)recordIndex * 4;
    float minX = *(float*)((uint8_t*)data + recordOffset * 8 + 0x34);
    float minY = *(float*)((uint8_t*)data + recordOffset * 8 + 0x38);
    float minZ = *(float*)((uint8_t*)data + recordOffset * 8 + 0x3c);
    float maxX = *(float*)((uint8_t*)data + recordOffset * 8 + 0x44);
    float maxY = *(float*)((uint8_t*)data + recordOffset * 8 + 0x48);
    float maxZ = *(float*)((uint8_t*)data + recordOffset * 8 + 0x4c);

    int32_t index = 0;
    while (mask != 0)
    {
        if (index >= 32)
            break;

        unsigned long bit;
        _BitScanForward(&bit, mask);
        index += (int32_t)bit;

        int64_t pointIndex = (int64_t)index;
        int64_t pointOffset = pointIndex + pointIndex * 2;
        Point_1429038b0* point = (Point_1429038b0*)((uint8_t*)container->points + pointOffset * 4);

        if (point->x >= minX && maxX >= point->x &&
            point->y >= minY && maxY >= point->y &&
            point->z >= minZ && maxZ >= point->z)
        {
            result |= 1u << index;
        }

        ++index;
        mask >>= bit + 1;
    }

    if (result == 0)
        return false;

    int32_t writeIndex = data->currentIndex;
    int64_t writeOffset = (int64_t)writeIndex + (int64_t)writeIndex * 4;
    *(uint32_t*)((uint8_t*)data + writeOffset * 8 + 0x58) = result;
    return true;
}
}   // namespace f4m_1429038b0

// @f4 0x142903990
namespace f4m_142903990 {
namespace Umbra
{
class QueryContext;
class ImpTome;
class TagManager;
struct Vector3;
struct Cell;

// src: reasoned names for counts in the serialized tile.
struct TileCounts
{
    uint32_t cells : 16;
    uint32_t flags : 16;
};

// src: reasoned names from the tile lookup and the packed cell count.
struct ImpTile
{
    float boundsMinX;
    float boundsMinY;
    float boundsMinZ;
    float boundsMaxX;
    float boundsMaxY;
    float boundsMaxZ;
    uint32_t treeOffset;
    uint32_t treeSize;
    uint32_t splitOffset;
    uint32_t cellMapOffset;
    uint32_t cellOffset;
    uint32_t portalOffset;
    uint32_t clusterOffset;
    TileCounts counts;

    TileCounts getCounts() const { return counts; }
    int FUN_1428e3c60(int nodeIndex, const Vector3& position) const;
};

// src: reasoned name for the tile mapping record filled by the query.
struct TileMapping
{
    const ImpTome* tome;
    const void* tree;
    const void* splits;
    const Cell* cells;
    const void* portals;
    const TagManager* tags;
    const ImpTile* tile;
    const void* clusters;
    const void* objects;
    const void* cellMap;
};

// src: reasoned names for the two indices returned by the lookup.
struct CellLocation
{
    CellLocation(int tileIndex = -1, int cellIndex = -1) : tileIndex(tileIndex), cellIndex(cellIndex)
    {
    }

    int tileIndex;
    int cellIndex;
};

// src: QueryContext is named by its tile mapping member.
class QueryContext
{
public:
    CellLocation findCell(const Vector3& position);

private:
    int FUN_142904120(const Vector3& position);
    void FUN_142904ea0(TileMapping& mapping, int tileIndex);
    int FUN_142903fa0(const ImpTile& tile, const Vector3& position);
};

// src: reasoned as a lookup of the tile and cell containing a position.
CellLocation QueryContext::findCell(const Vector3& position)
{
    int tileIndex = FUN_142904120(position);
    if (tileIndex == -1) {
        return CellLocation();
    }

    TileMapping mapping;
    mapping.tile = nullptr;
    FUN_142904ea0(mapping, tileIndex);
    if (!mapping.tile) {
        return CellLocation();
    }

    const ImpTile& tile = *mapping.tile;
    int nodeIndex = FUN_142903fa0(tile, position);
    if (nodeIndex == -1) {
        return CellLocation();
    }

    int cellIndex = tile.FUN_1428e3c60(nodeIndex, position);
    TileCounts counts = tile.getCounts();
    if (cellIndex >= static_cast<int>(counts.cells)) {
        cellIndex = -1;
    }
    return CellLocation(tileIndex, cellIndex);
}
}
}   // namespace f4m_142903990

// @f4 0x142903a50
namespace f4m_142903a50 {
struct Object;
struct Cell;
struct SearchResult;

struct Cell
{
    int m0; // +0x0
    int m4; // +0x4
};

struct SearchResult
{
    uint8_t data[0x30]; // +0x0
    void* node; // +0x30
    uint8_t tail[0x18]; // +0x38
};

void __declspec(noalias) FUN_142903990(void*, Cell*, void*);
void __declspec(noalias) FUN_142904ea0(void*, SearchResult*, int);
extern "C" int __declspec(noalias) FUN_142904540(void*, int);

__declspec(noalias) int FUN_142903a50(Object* apArg1, void* apArg2)
{
    Cell cell;
    FUN_142903990(apArg1, &cell, apArg2);
    if (cell.m0 != -1 && cell.m4 != -1)
    {
        SearchResult result;
        result.node = 0;
        FUN_142904ea0(apArg1, &result, cell.m0);
        if (result.node != 0)
        {
            return FUN_142904540(result.node, cell.m4);
        }
    }
    return -1;
}
}   // namespace f4m_142903a50

// @f4 0x142903fa0
namespace f4m_142903fa0 {
// Umbra runtime: finds the kd-tree leaf of one tile that holds a point.
// Class and field names follow the Umbra code around it; the ones nothing names are reasoned guesses.

namespace Umbra
{

class Vector3
{
public:
    Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
    Vector3(const Vector3& v) : x(v.x), y(v.y), z(v.z) {}

    float x;
    float y;
    float z;
};

class AABB
{
public:
    AABB(const Vector3& mn, const Vector3& mx) {
        m_min = mn; m_max = mx;
    }

    Vector3 m_min;
    Vector3 m_max;
};

class StackAlloc
{
public:
    void* allocate(size_t size, const char* info)
    {
        uint8_t* p = m_current;
        uint8_t* next = p + ((size + 15) & ~(size_t)15);
        if (next > m_end)
            return NULL;
        m_current = next;
        return p;
    }
    void deallocate(void* ptr)
    {
        if (ptr)
            m_current = (uint8_t*)ptr;
    }

    StackAlloc* m_parent;
    uint8_t* m_start;
    uint8_t* m_end;
    uint8_t* m_current;
};

class QueryState;

struct QueryContext
{
    QueryState* m_state;
    StackAlloc m_allocator;
};

// An array stored as an offset from a base pointer.
class DataArray
{
public:
    DataArray(const void* base, uint32_t offset, int elemSize, int count)
        : m_base(base), m_offset(offset), m_elemSize(elemSize), m_count(count) {}

    const void* getPtr() const { return m_offset == 0 ? NULL : (const uint8_t*)m_base + m_offset; }

    const void* m_base;
    uint32_t m_offset;
    int m_elemSize;
    int m_count;
};

class KDTree
{
public:
    KDTree(int numNodes, const uint32_t* treeData, const DataArray& splitValues)
        : m_numNodes(numNodes),
          m_nodeTypes(treeData),
          m_lut(m_nodeTypes + (uint32_t)getNodeTypeWords(numNodes)),
          m_splitValues(splitValues)
    {
    }

    static int getNodeTypeWords(int numNodes) { return (numNodes * 2 + 31) >> 5; }
    static int getLUTSize(int numNodes);

    int m_numNodes;
    const uint32_t* m_nodeTypes;   // two bits per node
    const uint32_t* m_lut;
    DataArray m_splitValues;
};

class ImpTile
{
public:
    int getNumTreeNodes() const { return m_treeNodes >> 5; }
    DataArray getTreeData() const
    {
        int numNodes = getNumTreeNodes();
        return DataArray(this, m_treeDataOffset, 4, KDTree::getNodeTypeWords(numNodes) + (KDTree::getLUTSize(numNodes) >> 2));
    }
    DataArray getSplitValues() const { return DataArray(this, m_splitValueOffset, 4, m_numSplitValues); }

    Vector3 m_treeMin;
    Vector3 m_treeMax;
    uint32_t m_treeNodes;          // node count in the high 27 bits
    uint32_t m_treeDataOffset;
    uint32_t uiUnknown20;          // meaning unknown
    int m_numSplitValues;
    uint32_t m_splitValueOffset;
};

// The node the search ends in: its bounds and index.
struct TraverseNode
{
    TraverseNode() : m_nodeIndex(-1) {}

    Vector3 m_mn;
    int m_nodeIndex;
    Vector3 m_mx;
    uint32_t uiUnknown1C;          // meaning unknown
};

class TreeTraversal;

}

using namespace Umbra;

TreeTraversal* FUN_1429028d0(void* memory);
bool FUN_1428e2450(TreeTraversal* traversal, const KDTree& tree, const AABB& bounds, const Vector3& point, TraverseNode& node);
int FUN_1428e3630(const KDTree& tree, int nodeIndex);

// src: reasoned name (looks up the leaf of a tile's kd-tree that contains a point; leaf index = node index minus inner nodes before it)
int FUN_142903fa0(QueryContext& context, const ImpTile* tile, const Vector3& point)
{
    if (!tile->getNumTreeNodes())
        return -1;

    KDTree tree(tile->getNumTreeNodes(), (const uint32_t*)tile->getTreeData().getPtr(), tile->getSplitValues());
    TraverseNode node;
    int leaf = -1;

    void* memory = context.m_allocator.allocate(0x690, NULL);
    TreeTraversal* traversal = memory ? FUN_1429028d0(memory) : NULL;
    if (traversal)
    {
        if (FUN_1428e2450(traversal, tree, AABB(tile->m_treeMin, tile->m_treeMax), point, node))
        {
            int nodeIndex = node.m_nodeIndex;
            leaf = nodeIndex - FUN_1428e3630(tree, nodeIndex);
        }
        context.m_allocator.deallocate(traversal);
    }
    return leaf;
}
}   // namespace f4m_142903fa0
