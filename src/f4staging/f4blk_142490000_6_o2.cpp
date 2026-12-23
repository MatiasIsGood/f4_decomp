// src/f4staging/f4blk_142490000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>

// @f4 0x142496db0
namespace f4m_142496db0 {
// src: PC_PDB_2019 0x142496db0
// BSTArray<FastNavMeshEdgeLocationProxy,BSScrapArrayAllocator>::ConstructItems<FastNavMeshEdgeLocationProxy const&>
// (BSPathfinding/BSPathfind.cpp)

struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};

class BSNavmesh;

struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& o) : pNavMesh(o.pNavMesh), usTriangle(o.usTriangle) {}
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;
};

struct FastNavMeshEdgeLocationProxy {
    BSFastNavmeshEdgeLocation Edge;
    float fSqrDistToLocation;
    float fzDelta;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class A0>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0);
};

template <class T, class Allocator>
template <class A0>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0)
{
    T* p = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        ::new (p) T(aP0);
        ++p;
    }
}

template void BSTArray<FastNavMeshEdgeLocationProxy, BSScrapArrayAllocator>::ConstructItems<const FastNavMeshEdgeLocationProxy&>(unsigned int, unsigned int, const FastNavMeshEdgeLocationProxy&);
}   // namespace f4m_142496db0

// @f4 0x142496fa0
namespace f4m_142496fa0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
};

class BSNavmesh;
struct BSFastNavmeshTriHandle {
    const BSNavmesh* pNavMesh;
    unsigned short usTriangle;
    BSFastNavmeshTriHandle(BSNavmesh* mesh, unsigned short triangle)
        : pNavMesh(mesh), usTriangle(triangle) {}
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdge;
    BSFastNavmeshEdgeHandle(BSNavmesh* mesh, unsigned short triangle, int edge)
        : BSFastNavmeshTriHandle(mesh, triangle), iEdge(edge) {}
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;
    BSFastNavmeshEdgeLocation(BSNavmesh* mesh, unsigned short triangle, int edge, const NiPoint3& point)
        : BSFastNavmeshEdgeHandle(mesh, triangle, edge), Location(point) {}
};

class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1, class P2, class P3>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0, P1 aP1, P2 aP2, P3 aP3);
};

template<> template<>
// src: PC_PDB_2019 0x142496fa0
void BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>::ConstructItems<BSNavmesh*, unsigned short, int, NiPoint3>(
    unsigned aiStartIndex, unsigned aiCount, BSNavmesh* aP0, unsigned short aP1, int aP2, NiPoint3 aP3)
{
    BSFastNavmeshEdgeLocation* next = static_cast<BSFastNavmeshEdgeLocation*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSFastNavmeshEdgeLocation(aP0, aP1, aP2, aP3);
}
}   // namespace f4m_142496fa0
