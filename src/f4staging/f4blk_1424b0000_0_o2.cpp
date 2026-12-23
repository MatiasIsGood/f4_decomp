// src/f4staging/f4blk_1424b0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1424b0090
namespace f4m_1424b0090 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1424b0090Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSTArray on the scrap heap.  src: PC_PDB_2019 BSScrapArray
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(pBuffer)[index]; }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(pBuffer)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown1424b0090Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(T));
        functor.vtable = DAT_142c496c8;
        T* slot = static_cast<T*>(pBuffer) + index;
        if (slot) {
            *slot = item;
        }
    }
};

// A navmesh triangle: its three vertices and its three neighbours.  src: PC_PDB_2019 BSNavmeshTriangle
struct BSNavmeshTriangle {
    uint16_t Vertices[3];
    uint16_t Triangles[3];
    float fHeight;
    uint32_t TriangleFlags;
    uint8_t ucTraversalFlags;
};

// The triangles of a BSNavmesh, on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown1424b0090TriangleArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSNavmeshTriangle& operator[](uint32_t index) { return static_cast<BSNavmeshTriangle*>(data)[index]; }
};

// A navigation mesh.  src: PC_PDB_2019 BSNavmesh
class BSNavmesh {
public:
    virtual ~BSNavmesh();

    void GetVerticesForTriangles(const BSScrapArray<uint16_t>& arTrianglesList, BSScrapArray<uint16_t>& arReturnVertexArray);

    uint32_t refCount;
    uint64_t Vertices;
    uint64_t unk18;
    uint64_t unk20;
    Unknown1424b0090TriangleArray Triangles;
};

// src: PC_PDB_2019 0x1424b0090
// Collects the vertices of the listed triangles, each vertex once.
void BSNavmesh::GetVerticesForTriangles(const BSScrapArray<uint16_t>& arTrianglesList, BSScrapArray<uint16_t>& arReturnVertexArray)
{
    uint32_t count = arTrianglesList.size;
    for (uint32_t i = 0; i < count; ++i) {
        BSNavmeshTriangle& triangle = Triangles[arTrianglesList[i]];
        for (uint32_t j = 0; j < 3; ++j) {
            uint16_t vertex = triangle.Vertices[j];
            if (arReturnVertexArray.GetItemIndex(vertex) == (uint32_t)-1) {
                arReturnVertexArray.Add(vertex);
            }
        }
    }
}
}   // namespace f4m_1424b0090

// @f4 0x1424b01e0
namespace f4m_1424b01e0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class Unknown1424b01e0ScrapAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1424b01e0Functor {
    const void* const* vtable;
    Unknown1424b01e0ScrapAllocator* allocator;
};

// A BSTArray on the scrap heap.  src: PC_PDB_2019 0x1424b01e0 (BSScrapArray)
template <class T>
class BSScrapArray : public Unknown1424b01e0ScrapAllocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(pBuffer)[index]; }

    void Add(const T& item)
    {
        Unknown1424b01e0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(T));
        functor.vtable = DAT_142c496c8;
        new (static_cast<T*>(pBuffer) + index) T(item);
    }
};

// One triangle of a navmesh: its vertices, the triangles across its edges and its flags.
// src: PC_PDB_2019 (class BSNavmeshTriangle)
struct BSNavmeshTriangle {
    uint16_t Vertices[3];
    uint16_t Triangles[3];
    float fHeight;
    uint32_t TriangleFlags;
    uint8_t ucTraversalFlags;
};

// A BSTArray of triangles on the heap allocator.
class Unknown1424b01e0TriangleArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSNavmeshTriangle& operator[](uint32_t index) { return static_cast<BSNavmeshTriangle*>(data)[index]; }
};

// A navigation mesh.  src: PC_PDB_2019 0x1424b01e0 (class layout)
class BSNavmesh {
public:
    virtual ~BSNavmesh();

    void GetExtraEdgeInfoForTriangles(const BSScrapArray<uint16_t>& arTrianglesList, BSScrapArray<uint16_t>& arReturnInfoArray);

    uint32_t uiRefCount;
    BSTArrayHeapAllocator Vertices;
    uint32_t VerticesSize;
    Unknown1424b01e0TriangleArray Triangles;
};

// src: PC_PDB_2019 0x1424b01e0
void BSNavmesh::GetExtraEdgeInfoForTriangles(const BSScrapArray<uint16_t>& arTrianglesList, BSScrapArray<uint16_t>& arReturnInfoArray)
{
    for (uint32_t i = 0; i < arTrianglesList.size; ++i) {
        BSNavmeshTriangle& triangle = Triangles[arTrianglesList[i]];
        for (uint32_t edge = 0; edge < 3; ++edge) {
            if (triangle.TriangleFlags & (1 << edge)) {
                uint16_t edgeInfo = triangle.Triangles[edge];
                arReturnInfoArray.Add(edgeInfo);
            }
        }
    }
}
}   // namespace f4m_1424b01e0

// @f4 0x1424b0310
namespace f4m_1424b0310 {
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
  public:
    T &operator[](unsigned index) const { return static_cast<T *>(data)[index]; }
};

struct BSNavmeshTriangle {
    unsigned short Vertices[3], Triangles[3];
    float fHeight;
    unsigned TriangleFlags;
    unsigned char ucTraversalFlags;
};
struct BSNavmeshTriangleEdgePortal {
    unsigned otherMeshID;
    unsigned short triangle;
    unsigned char edgeIndex;
};
struct BSNavmeshEdgeExtraInfo {
    unsigned type;
    BSNavmeshTriangleEdgePortal portal;
};
struct BSNavmeshVertex;
extern unsigned DAT_1438a3a7c;

class BSNavmesh;
struct TriangleLocation {
    BSNavmesh *mesh;
    unsigned short triangle;
};
struct EdgeLocation {
    TriangleLocation location;
    int index;
};
class BSNavmesh {
  public:
    virtual ~BSNavmesh();
    virtual unsigned QNavmeshID() const = 0;
    unsigned refCount;
    BSTArray<BSNavmeshVertex> Vertices;
    BSTArray<BSNavmeshTriangle> Triangles;
    BSTArray<BSNavmeshEdgeExtraInfo> ExtraEdgeInfo;
    bool FUN_1424af190(unsigned short, int, BSNavmesh *&, unsigned short &, int &);
    unsigned short FUN_1424aea90(unsigned short, int);
    void FUN_1424ae960(unsigned short);
    void FUN_1424ae760(unsigned short, int, unsigned short);
    BSNavmeshEdgeExtraInfo *FindOtherEdge(unsigned short aiTriIndex, int edge) {
        EdgeLocation otherEdge;
        FUN_1424af190(aiTriIndex, edge, otherEdge.location.mesh, otherEdge.location.triangle,
                      otherEdge.index);
        if (!otherEdge.location.mesh || static_cast<unsigned>(otherEdge.index) > 2)
            return 0;
        if (!(otherEdge.location.mesh->Triangles[otherEdge.location.triangle].TriangleFlags &
              (1u << otherEdge.index)))
            return 0;
        unsigned index = otherEdge.location.mesh->Triangles[otherEdge.location.triangle]
                             .Triangles[otherEdge.index];
        return index < otherEdge.location.mesh->ExtraEdgeInfo.size
                   ? &otherEdge.location.mesh->ExtraEdgeInfo[index]
                   : 0;
    }
    void FlipTriangle(unsigned short aiTriIndex);
};

// src: PC_PDB_2019 0x1424b0310
void BSNavmesh::FlipTriangle(unsigned short aiTriIndex) {
    BSNavmeshTriangle &tri = Triangles[aiTriIndex];
    unsigned short vertex = tri.Vertices[1];
    tri.Vertices[1] = tri.Vertices[0];
    tri.Vertices[0] = vertex;
    bool first = (tri.TriangleFlags & 1) != 0;
    bool second = (tri.TriangleFlags & 2) != 0;
    if (first) {
        BSNavmeshEdgeExtraInfo *info = FindOtherEdge(aiTriIndex, 0);
        if (info) {
            info->portal.otherMeshID = QNavmeshID();
            info->portal.triangle = aiTriIndex;
            info->portal.edgeIndex = 1;
        }
    }
    if (second) {
        BSNavmeshEdgeExtraInfo *info = FindOtherEdge(aiTriIndex, 1);
        if (info) {
            info->portal.otherMeshID = QNavmeshID();
            info->portal.triangle = aiTriIndex;
            info->portal.edgeIndex = 0;
        }
    }
    unsigned short other = tri.Triangles[1];
    tri.Triangles[1] = tri.Triangles[0];
    if (first)
        tri.TriangleFlags |= 2;
    else
        tri.TriangleFlags &= ~2u;
    tri.Triangles[0] = other;
    if (second)
        tri.TriangleFlags |= 1;
    else
        tri.TriangleFlags &= ~1u;
    if ((tri.TriangleFlags & DAT_1438a3a7c) > 0u) {
        unsigned short uscoverEdgeIndexArray[3];
        uscoverEdgeIndexArray[0] = FUN_1424aea90(aiTriIndex, 0);
        uscoverEdgeIndexArray[1] = FUN_1424aea90(aiTriIndex, 1);
        uscoverEdgeIndexArray[2] = FUN_1424aea90(aiTriIndex, 2);
        FUN_1424ae960(aiTriIndex);
        for (unsigned edge = 0; edge < 3; ++edge) {
            if (uscoverEdgeIndexArray[edge] != 0xffff)
                FUN_1424ae760(aiTriIndex, edge < 2 ? !edge : edge, uscoverEdgeIndexArray[edge]);
        }
    }
}
}   // namespace f4m_1424b0310

// @f4 0x1424b0830
namespace f4m_1424b0830 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3& operator=(const NiPoint3& p) { x = p.x; y = p.y; z = p.z; return *this; }
};

struct BSNavmeshVertex {
    NiPoint3 location;
};
struct BSNavmeshTriangle {
    unsigned short vertices[3];
    unsigned short triangles[3];
    unsigned short extraInfo;
    unsigned short flags;
    unsigned char pad[8];
};

template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](unsigned int i) { return static_cast<T*>(data)[i]; }
    const T& operator[](unsigned int i) const { return static_cast<const T*>(data)[i]; }
};

class BSIntrusiveRefCounted {
public:
    unsigned int uiRefCount;
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    BSTArray<BSNavmeshVertex> Vertices;
    BSTArray<BSNavmeshTriangle> Triangles;
    unsigned int GetTriangleCount() const { return Triangles.size; }
    const BSNavmeshTriangle& GetTriangle(unsigned short aTriangle) const { return Triangles[aTriangle]; }
    const NiPoint3& GetVertexLocation(unsigned short aVertex) const { return Vertices[aVertex].location; }
    bool ComputeGeometricBounds(NiPoint3& arRetMin, NiPoint3& arRetMax);
};

// src: PC_PDB_2019 0x1424b0830
bool BSNavmesh::ComputeGeometricBounds(NiPoint3& arRetMin, NiPoint3& arRetMax) {
    if (GetTriangleCount()) {
        NiPoint3 max = GetVertexLocation(GetTriangle(0).vertices[0]);
        NiPoint3 min = max;
        for (unsigned int i = 0; i < GetTriangleCount(); ++i) {
            const BSNavmeshTriangle& tri = GetTriangle((unsigned short)i);
            for (int j = 0; j < 3; ++j) {
                NiPoint3 v = GetVertexLocation(tri.vertices[j]);
                if (!(v.x >= min.x)) min.x = v.x;
                if (!(v.y >= min.y)) min.y = v.y;
                if (!(v.z >= min.z)) min.z = v.z;
                if (v.x > max.x) max.x = v.x;
                if (v.y > max.y) max.y = v.y;
                if (v.z > max.z) max.z = v.z;
            }
        }
        arRetMin = min;
        arRetMax = max;
        return true;
    }
    return false;
}
}   // namespace f4m_1424b0830
