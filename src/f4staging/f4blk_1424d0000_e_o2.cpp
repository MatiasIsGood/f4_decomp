// src/f4staging/f4blk_1424d0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <type_traits>
#include "TESForm.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1424deee0
namespace f4m_1424deee0 {
struct NavTriangle
{
    uint16_t vertices[3];
    uint16_t neighbors[3];
    uint32_t edgeData;
    uint32_t flags;
    uint32_t triangleData;

    enum { Disconnected = 0xffff, Removed = 0x20 };

    void UnlinkNeighbor(uint16_t triangle)
    {
        uint32_t edgeFlags = flags;
        uint32_t edge = 0;
        size_t slot = 0;
        uint32_t mask = 1;
        for (; edge < 3; ++edge, ++slot, mask = _rotl(mask, 1))
        {
            if (!(edgeFlags & (1u << edge)) && neighbors[slot] == triangle)
            {
                flags = edgeFlags & ~mask;
                neighbors[slot] = Disconnected;
                neighbors[edge] = Disconnected;
                break;
            }
        }
    }
};

struct NavMeshData
{
    std::aligned_storage<0x50, 8>::type meshState;
    NavTriangle* triangles;
};

struct NavMesh
{
    NavMeshData* mesh;
};

void FUN_1424deee0(NavMesh* mesh, uint16_t triangleIndex)
{
    const uint16_t disconnected = NavTriangle::Disconnected;
    NavTriangle& triangle = mesh->mesh->triangles[triangleIndex];
    uint32_t edgeMask = 1;
    uint16_t* neighborIndex = triangle.neighbors;
    size_t edgesRemaining = 3;
    do
    {
        if (!(triangle.flags & edgeMask) && *neighborIndex != disconnected)
        {
            NavTriangle& neighbor = mesh->mesh->triangles[*neighborIndex];
            neighbor.UnlinkNeighbor(triangleIndex);
        }
        edgeMask = _rotl(edgeMask, 1);
        ++neighborIndex;
    } while (--edgesRemaining);
    triangle.flags |= NavTriangle::Removed;
}
}   // namespace f4m_1424deee0

// @f4 0x1424defc0
namespace f4m_1424defc0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    // src: f4decomp_symbols.json (BSScrapArrayAllocator::Deallocate)
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1424defc0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// One triangle of a navmesh.  src: PC_PDB_2019 BSNavmeshTriangle
struct BSNavmeshTriangle {
    bool IsDeleted() const { return (TriangleFlags >> 5) & 1; }

    uint16_t Vertices[3];
    uint16_t Triangles[3];
    float fHeight;
    uint32_t TriangleFlags;
    uint8_t ucTraversalFlags;
};

// A BSTArray of triangles on the heap allocator.
struct Unknown1424defc0TriangleArray {
    BSNavmeshTriangle& operator[](uint32_t index) { return static_cast<BSNavmeshTriangle*>(allocator.data)[index]; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A BSTArray of vertices on the heap allocator.
struct Unknown1424defc0VertexArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The pathing data of a navmesh.  src: PC_PDB_2019 BSNavmesh
class BSNavmesh {
public:
    virtual ~BSNavmesh();

    uint32_t refCount;
    Unknown1424defc0VertexArray Vertices;
    Unknown1424defc0TriangleArray Triangles;
};

// src: PC_PDB_2019 NavMesh (base TESChildCell)
class TESChildCell {
public:
    virtual ~TESChildCell();
};

// src: PC_PDB_2019 NavMesh
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    uint16_t GetTriangleCount() { return static_cast<uint16_t>(Triangles.base.size); }
};

// src: PC_PDB_2019 0x1424defc0 (BSTSmartPointer<NavMesh>)
struct Unknown1424defc0NavMeshPtr {
    NavMesh* operator->() const { return pointer; }
    operator NavMesh*() const { return pointer; }

    NavMesh* pointer;
};

// A triangle of a navmesh.  src: PC_PDB_2019 BSFastNavmeshTriHandle
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle(BSNavmesh* apNavMesh, uint16_t ausTriangle) : pNavMesh(apNavMesh), usTriangle(ausTriangle) {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : pNavMesh(other.pNavMesh), usTriangle(other.usTriangle) {}

    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

// An edge of a navmesh triangle.  src: PC_PDB_2019 BSFastNavmeshEdgeHandle
struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle {
    BSFastNavmeshEdgeHandle(BSNavmesh* apNavMesh, uint16_t ausTriangle, int aiEdgeIndex) : BSFastNavmeshTriHandle(apNavMesh, ausTriangle), iEdgeIndex(aiEdgeIndex) {}
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& other) : BSFastNavmeshTriHandle(other), iEdgeIndex(other.iEdgeIndex) {}

    int iEdgeIndex;
};

// A BSScrapArray of edges.  src: PC_PDB_2019 0x1424defc0 (BSScrapArray<BSFastNavmeshEdgeHandle>)
class Unknown1424defc0EdgeArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Clear()
    {
        if (pBuffer) {
            Deallocate();
            size = 0;
        }
    }

    void Add(const BSFastNavmeshEdgeHandle& item)
    {
        Unknown1424defc0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(BSFastNavmeshEdgeHandle));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<BSFastNavmeshEdgeHandle*>(pBuffer) + index) BSFastNavmeshEdgeHandle(item);
        }
    }
};

// Collects the open edges (no neighbour, not a portal) of the navmesh's triangles from aStartTriIndex to aEndTriIndex.
// src: PC_PDB_2019 0x1424defc0 (GatherOpenEdges, file-local)
void FUN_1424defc0(const Unknown1424defc0NavMeshPtr& arspNavmesh, Unknown1424defc0EdgeArray& arOpenEdgesA, uint16_t aStartTriIndex, uint16_t aEndTriIndex)
{
    arOpenEdgesA.Clear();
    int count = arspNavmesh->GetTriangleCount();
    for (uint16_t tri = aStartTriIndex; tri < count && tri <= aEndTriIndex; ++tri) {
        BSNavmeshTriangle* pTri = &arspNavmesh->Triangles[tri];
        if (pTri && !pTri->IsDeleted()) {
            for (int edge = 0; edge < 3; ++edge) {
                if (!(pTri->TriangleFlags & (1 << edge)) && pTri->Triangles[edge] == 0xffff) {
                    NavMesh* navmesh = arspNavmesh;
                    arOpenEdgesA.Add(BSFastNavmeshEdgeHandle(navmesh, tri, edge));
                }
            }
        }
    }
}
}   // namespace f4m_1424defc0
