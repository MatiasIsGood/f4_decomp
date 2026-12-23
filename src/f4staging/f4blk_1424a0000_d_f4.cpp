// src/f4staging/f4blk_1424a0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include <new>

// @f4 0x1424ad110
namespace f4m_1424ad110 {
struct Vertex_1424ad110 {
    float x;
    float y;
    float z;
};

struct Triangle_1424ad110 {
    uint16_t vertices[3];
    uint16_t unk06;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
};

template <class T>
struct HeapArray_1424ad110 {
    BSTArrayHeapAllocator allocator;
    T* Data() const { return static_cast<T*>(allocator.data); }

    // Fills the slot with the last element and drops the last element.
    void RemoveFast(uint32_t index)
    {
        const uint32_t size = base.size;
        const uint32_t following = size - index - 1;
        const uint32_t count = following < 1 ? following : 1;
        base.MoveItems(allocator.data, index, size - count, count, sizeof(T));
        --base.size;
    }
    BSTArrayBase base;
};

struct Mesh_1424ad110 {
    void* vtable;
    uint64_t unk08;
    HeapArray_1424ad110<Vertex_1424ad110> vertices;
    HeapArray_1424ad110<Triangle_1424ad110> triangles;

    void RemoveVertex(uint16_t index);
};

// Sets the thread's memory context for the life of the object.
struct ContextScope_1424ad110 {
    ContextScope_1424ad110(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~ContextScope_1424ad110() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// Removes a vertex by moving the last vertex into its slot, then points the triangles that used the last vertex at
// the slot.
void Mesh_1424ad110::RemoveVertex(uint16_t index)
{
    ContextScope_1424ad110 context(72);
    vertices.RemoveFast(index);
    const uint32_t last = vertices.base.size;
    const uint32_t triangleCount = triangles.base.size;
    for (uint32_t i = 0; i < triangleCount; ++i) {
        if (triangles.Data()[i].vertices[0] == last) {
            triangles.Data()[i].vertices[0] = index;
        }
        if (triangles.Data()[i].vertices[1] == last) {
            triangles.Data()[i].vertices[1] = index;
        }
        if (triangles.Data()[i].vertices[2] == last) {
            triangles.Data()[i].vertices[2] = index;
        }
    }
}
}   // namespace f4m_1424ad110

// @f4 0x1424ad350
namespace f4m_1424ad350 {
struct BSNavmeshVertex;

class BSIntrusiveRefCounted {
protected:
    long refCount;
};

class AutoMemContext {
public:
    explicit AutoMemContext(uint32_t context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext() { DAT_146a8c9c0 = previousContext; }

private:
    uint32_t previousContext;
};

struct BSNavmeshTriangleEdgePortal {
    uint32_t meshID;
    uint16_t triangleIndex;
    uint8_t edgeIndex;
};

struct BSNavmeshEdgeExtraInfo {
    uint32_t flags;
    BSNavmeshTriangleEdgePortal portal;

    BSNavmeshEdgeExtraInfo(uint32_t meshID, uint16_t triangleIndex, uint8_t edgeIndex)
    {
        flags = 0;
        portal.meshID = meshID;
        portal.triangleIndex = triangleIndex;
        portal.edgeIndex = edgeIndex;
    }

    BSNavmeshEdgeExtraInfo(const BSNavmeshEdgeExtraInfo& other)
    {
        flags = other.flags;
        portal.meshID = other.portal.meshID;
        portal.triangleIndex = other.portal.triangleIndex;
        portal.edgeIndex = other.portal.edgeIndex;
    }
};

struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t edges[3];
    float height;
    uint32_t edgeFlags;
    uint8_t flags;

    void SetPortal(int edgeIndex, uint16_t extraEdgeIndex)
    {
        edgeFlags |= 1u << edgeIndex;
        edges[edgeIndex] = extraEdgeIndex;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }

    uint32_t Add(const T& element)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        const uint32_t index = BSTArrayBase::AddUninitialized(allocator, this->capacity, sizeof(T));
        if (index != UINT32_MAX)
            new (&(*this)[index]) T(element);
        return index;
    }
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetNavmeshID() const = 0;

    void CreatePortal(uint16_t sourceTriangleIndex, uint32_t sourceEdgeIndex, BSNavmesh* destNavmesh,
        uint16_t destTriangleIndex, uint32_t destEdgeIndex);

private:
    uint32_t AddPortal(const BSNavmeshEdgeExtraInfo& extraInfo)
    {
        const uint32_t navmeshMemoryContext = 0x48;
        AutoMemContext context(navmeshMemoryContext);
        return ExtraEdgeInfo.Add(extraInfo);
    }

    BSTArray<BSNavmeshVertex> Vertices;
    BSTArray<BSNavmeshTriangle> Triangles;
    BSTArray<BSNavmeshEdgeExtraInfo> ExtraEdgeInfo;
};

// src: PC_PDB_2019 0x1424ad350
void BSNavmesh::CreatePortal(uint16_t sourceTriangleIndex, uint32_t sourceEdgeIndex, BSNavmesh* destNavmesh,
    uint16_t destTriangleIndex, uint32_t destEdgeIndex)
{
    if (!destNavmesh || destNavmesh == this)
        return;

    const BSNavmeshEdgeExtraInfo destPortal(destNavmesh->GetNavmeshID(), destTriangleIndex, static_cast<uint8_t>(destEdgeIndex));
    const uint32_t sourcePortalIndex = AddPortal(destPortal);
    Triangles[sourceTriangleIndex].SetPortal(sourceEdgeIndex, static_cast<uint16_t>(sourcePortalIndex));

    const BSNavmeshEdgeExtraInfo sourcePortal(GetNavmeshID(), sourceTriangleIndex, static_cast<uint8_t>(sourceEdgeIndex));
    const uint32_t destPortalIndex = destNavmesh->AddPortal(sourcePortal);
    destNavmesh->Triangles[destTriangleIndex].SetPortal(destEdgeIndex, static_cast<uint16_t>(destPortalIndex));
}
}   // namespace f4m_1424ad350

// @f4 0x1424ad590
namespace f4m_1424ad590 {
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// class key unknown (no RTTI)
class BSNavmeshTriangle;

// src: RTTI
template <class T, class Allocator>
class BSTArray;

// The heap block of a BSTArray.  src: RTTI (class key)
class BSTArrayHeapAllocator;

template <>
class BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> {
public:
    // BSTArray<BSNavmeshTriangle,BSTArrayHeapAllocator>::Add(BSNavmeshTriangle&)  // src: modding community (Buffout 4 PDB)
    void FUN_1407461b0(BSNavmeshTriangle& value);
};

// src: RTTI (class key)
class BSNavmesh {
public:
    void AddTriangle(BSNavmeshTriangle& value);

    uint8_t pad00[0x28];
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> items;
};

// Forwards to the items in memory context 72.  src: modding community (Buffout 4 PDB)
void BSNavmesh::AddTriangle(BSNavmeshTriangle& value)
{
    MemoryContextScope context(72);
    items.FUN_1407461b0(value);
}
}   // namespace f4m_1424ad590

// @f4 0x1424ad5e0
namespace f4m_1424ad5e0 {
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// class key unknown (no RTTI)
class BSNavmeshEdgeExtraInfo;

// src: RTTI
template <class T, class Allocator>
class BSTArray;

// The heap block of a BSTArray.  src: RTTI (class key)
class BSTArrayHeapAllocator;

template <>
class BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> {
public:
    // BSTArray<BSNavmeshEdgeExtraInfo,BSTArrayHeapAllocator>::Add(BSNavmeshEdgeExtraInfo&)  // src: modding community (Buffout 4 PDB)
    void FUN_140746130(BSNavmeshEdgeExtraInfo& value);
};

// src: RTTI (class key)
class BSNavmesh {
public:
    void AddExtraEdgeInfo(BSNavmeshEdgeExtraInfo& value);

    uint8_t pad00[0x40];
    BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> items;
};

// Forwards to the items in memory context 72.  src: modding community (Buffout 4 PDB)
void BSNavmesh::AddExtraEdgeInfo(BSNavmeshEdgeExtraInfo& value)
{
    MemoryContextScope context(72);
    items.FUN_140746130(value);
}
}   // namespace f4m_1424ad5e0

// @f4 0x1424ad630
namespace f4m_1424ad630 {
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// class key unknown (no RTTI)
class BSNavmeshTriangleDoorPortal;

// src: RTTI
template <class T, class Allocator>
class BSTArray;

// The heap block of a BSTArray.  src: RTTI (class key)
class BSTArrayHeapAllocator;

template <>
class BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator> {
public:
    // BSTArray<BSNavmeshTriangleDoorPortal,BSTArrayHeapAllocator>::Add(BSNavmeshTriangleDoorPortal&)  // src: modding community (Buffout 4 PDB)
    void FUN_140746240(BSNavmeshTriangleDoorPortal& value);
};

// src: RTTI (class key)
class BSNavmesh {
public:
    void AddDoorPortal(BSNavmeshTriangleDoorPortal& value);

    uint8_t pad00[0x58];
    BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator> items;
};

// Forwards to the items in memory context 72.  src: modding community (Buffout 4 PDB)
void BSNavmesh::AddDoorPortal(BSNavmeshTriangleDoorPortal& value)
{
    MemoryContextScope context(72);
    items.FUN_140746240(value);
}
}   // namespace f4m_1424ad630

// @f4 0x1424ad680
namespace f4m_1424ad680 {
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    float x, y, z;
};

struct BSNavmeshVertex {
    explicit BSNavmeshVertex(const NiPoint3& point) : position(point) {}
    NiPoint3 position;
};

enum MEM_CONTEXT { kNavmesh = 0x48 };
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

private:
    MEM_CONTEXT previous;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }

    unsigned int Add(const T& item)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        const unsigned int index = this->AddUninitialized(allocator, this->capacity, sizeof(T));
        if (index != static_cast<unsigned int>(-1))
            new (static_cast<T*>(this->data) + index) T(item);
        return index;
    }
};

class BSNavmeshVertexArray : public BSTArray<BSNavmeshVertex> {};
struct BSIntrusiveRefCounted { long refCount; };

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    uint16_t GetOrCreateVertexAt(const NiPoint3& position, float tolerance);

    uint16_t AddVertex(const BSNavmeshVertex& vertex)
    {
        AutoMemContext context(kNavmesh);
        return static_cast<uint16_t>(vertices.Add(vertex));
    }
private:
    BSNavmeshVertexArray vertices;
};

// src: PC_PDB_2019 0x1424ad680
uint16_t BSNavmesh::GetOrCreateVertexAt(const NiPoint3& position, float tolerance)
{
    AutoMemContext context(kNavmesh);
    uint16_t index = 0xffff;
    if (tolerance > 0.0f) {
        const int count = static_cast<uint16_t>(vertices.size);
        const float squaredTolerance = tolerance * tolerance;
        for (uint16_t i = 0; i < count; ++i) {
            const NiPoint3& vertex = vertices[i].position;
            const float x = vertex.x - position.x;
            const float y = vertex.y - position.y;
            const float z = vertex.z - position.z;
            if (y * y + x * x + z * z <= squaredTolerance)
                index = i;
        }
        if (index != 0xffff)
            return index;
    }
    return AddVertex(BSNavmeshVertex(position));
}
}   // namespace f4m_1424ad680
