// src/f4staging/f4blk_140790000_9_f5_mbsscraparray-bstarray-nipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSPathingLocation.h"
#include "BSTArray_inst.h"
#include <intrin.h>

// @f4 0x1407994a0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1407994a0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

struct BSNavmeshTriangle {
    unsigned short Vertices[3], Triangles[3];
    float fHeight;
    unsigned TriangleFlags, traversal;
};
class BSNavmesh {
public:
    virtual ~BSNavmesh();
    volatile long refCount;
    BSTArray<NiPoint3, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
};
struct BSFastNavmeshTriLocation {
    BSNavmesh* navmesh;
    unsigned short triangle;
    unsigned char alignment[6];
    NiPoint3 point;
    BSFastNavmeshTriLocation(BSNavmesh* mesh, unsigned short index)
        : navmesh(mesh), triangle(index) {}
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& other)
        : navmesh(other.navmesh), triangle(other.triangle), point(other.point) {}
};
struct BSFastNavmeshEdgeHandle { void* mesh; unsigned short edge; void* neighbor; };
template<class T, template<class> class Policy> class BSTSmartPointer {
public:
    T* pPtr;
};
template<> class BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> {
public:
    BSNavmesh* pPtr;
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() {
        BSNavmesh* mesh = pPtr;
        if (mesh && _InterlockedDecrement(&mesh->refCount) == 0) delete mesh;
    }
};
template<class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray(unsigned count) {
        this->size = 0;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        this->InitialReserve(functor, count, sizeof(T));
    }
    ~BSScrapArray() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
    T& back() { return static_cast<T*>(this->data)[this->size - 1]; }
};
struct FindTriangleForLocationFilter { void* vtable; float distance, height; };
struct FindTriangleForLocationTraversableFilter : FindTriangleForLocationFilter { unsigned char ucTraversalFlags; };
class NavMeshSearchClosePoint { public: NavMeshSearchClosePoint(); ~NavMeshSearchClosePoint(); private: void* searchData[58]; };
struct BSPathingGoal { NiPoint3 TargetPoint; float fTargetAngleTolerance; BSPathingLocation Location; float parameters[3]; };
class PathingRequestClosePoint {
public:
    char requestBase[16];
    BSPathingLocation Start;
    float startParameters[2];
    BSPathingGoal Goal;
    char restrictionsAndSearchParameters[0x30];
    float actorHeight;
    char actorParameters[0x10];
    unsigned char traversalFlags;
    char avoidanceAndClosePointSettings[0xa5];
    bool bStochastic;
};
extern BSPathingLocation* FUN_142488de0(BSPathingLocation*, const BSPathingLocation&);
class VirtualPathingNodes {
public:
    // The copy constructor returns the owned location in the argument register.
    unsigned FUN_140288d40(BSPathingLocation*);
private:
    char storage[0x80];
};
class CurrentPathingNodes : public BSTArray<class BSPathingNode, BSTArrayHeapAllocator> {
public:
    // The caller supplies the constructed location and a point by value.
    unsigned FUN_1407990d0(BSPathingLocation*, NiPoint3);
};
class BSPathingSolution {
public:
    void* base;
    class VirtualPathingNodes VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex, iLastLoadedVirtualNodeIndex;
    class CurrentPathingNodes CurrentPathingNodes;
    void AddVirtualPathingNode(const BSPathingLocation& location) {
        BSPathingLocation copy;
        VirtualPathingNodes.FUN_140288d40(FUN_142488de0(&copy, location));
    }
    void AddPathingNode(const BSPathingLocation& location, const NiPoint3& offset) {
        BSPathingLocation copy;
        CurrentPathingNodes.FUN_1407990d0(FUN_142488de0(&copy, location), offset);
    }
};
typedef BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount> MeshPointer;
typedef BSTSmartPointer<PathingRequestClosePoint,BSTSmartPointerIntrusiveRefCount> RequestPointer;
typedef BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount> SolutionPointer;

extern __declspec(thread) unsigned DAT_146a8c9c0;
class MemoryContextScope {
public:
    explicit MemoryContextScope(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
private:
    unsigned previous;
};
extern const float DAT_142c4b1c4;
extern const NiPoint3 DAT_145c08da0;
extern void FUN_14248c5c0(FindTriangleForLocationTraversableFilter*, unsigned char, float, float);
extern bool FUN_142489fb0(BSPathingLocation*, FindTriangleForLocationFilter&);
extern bool FUN_1424898f0(const BSPathingLocation*, MeshPointer&, unsigned short&);
// The initializer receives the search object as its storage and returns that address.
extern NavMeshSearchClosePoint* FUN_140780b80(NavMeshSearchClosePoint*);
extern void FUN_140780bc0(NavMeshSearchClosePoint*);
inline NavMeshSearchClosePoint::NavMeshSearchClosePoint() { FUN_140780b80(this); }
inline NavMeshSearchClosePoint::~NavMeshSearchClosePoint() { FUN_140780bc0(this); }
extern bool FUN_140780c10(NavMeshSearchClosePoint*, const RequestPointer&, const BSFastNavmeshTriLocation&,
                          BSScrapArray<BSFastNavmeshTriLocation>&, BSScrapArray<BSFastNavmeshEdgeHandle>&);
extern void FUN_1424c9220(const NiPoint3&, const NiPoint3&, const NiPoint3&, NiPoint3&);
extern BSPathingLocation* FUN_142488e90(BSPathingLocation*, const BSFastNavmeshTriLocation&);
extern BSPathingLocation& FUN_1424891f0(BSPathingLocation*, const BSPathingLocation&);
extern void FUN_1424891c0(BSPathingLocation*);
extern void FUN_14249cb80(BSPathingSolution*, int, int);

class PathBuilderClosePointPath {
public:
    bool BuildPath(const RequestPointer& aspRequest, SolutionPointer& aspRetSolution) const;
};
// src: PC_PDB_2019 0x1407994a0
bool PathBuilderClosePointPath::BuildPath(const RequestPointer& aspRequest, SolutionPointer& aspRetSolution) const {
    MemoryContextScope pathingContext(0x47);
    bool result = false;
    FindTriangleForLocationTraversableFilter filter;
    FUN_14248c5c0(&filter, aspRequest.pPtr->traversalFlags, 0.0f, DAT_142c4b1c4);
    if (FUN_142489fb0(&aspRequest.pPtr->Start, filter)) {
        MeshPointer spNavMesh;
        unsigned short stri = 0xffff;
        if (FUN_1424898f0(&aspRequest.pPtr->Start, spNavMesh, stri)) {
            BSFastNavmeshTriLocation startNode(spNavMesh.pPtr, stri);
            NavMeshSearchClosePoint closePointSearch;
            {
                BSScrapArray<BSFastNavmeshTriLocation> nodes(32);
                BSScrapArray<BSFastNavmeshEdgeHandle> links(32);
                if (FUN_140780c10(&closePointSearch, aspRequest, startNode, nodes, links)) {
                    if (!aspRequest.pPtr->bStochastic) {
                        BSFastNavmeshTriLocation goalTriLoc(nodes.back());
                        BSNavmesh* mesh = goalTriLoc.navmesh;
                        unsigned short triangle = goalTriLoc.triangle;
                        const BSNavmeshTriangle& tri = static_cast<BSNavmeshTriangle*>(mesh->Triangles.data)[triangle];
                        NiPoint3 verts[3];
                        verts[0] = static_cast<NiPoint3*>(mesh->Vertices.data)[tri.Vertices[0]];
                        verts[1] = static_cast<NiPoint3*>(mesh->Vertices.data)[tri.Vertices[1]];
                        verts[2] = static_cast<NiPoint3*>(mesh->Vertices.data)[tri.Vertices[2]];
                        NiPoint3 goalPt;
                        FUN_1424c9220(verts[0], verts[1], verts[2], goalPt);
                        goalPt.z += aspRequest.pPtr->actorHeight < tri.fHeight ? aspRequest.pPtr->actorHeight : tri.fHeight;
                        BSFastNavmeshTriLocation endNode(mesh, triangle);
                        endNode.point = goalPt;
                        BSPathingLocation goal;
                        FUN_142488e90(&goal, endNode);
                        BSPathingLocation& target = aspRequest.pPtr->Goal.Location;
                        unsigned char clientData = target.uiClientData;
                        FUN_1424891f0(&target, goal);
                        target.uiClientData = clientData;
                        FUN_1424891c0(&goal);
                    }
                    const BSPathingLocation& start = aspRequest.pPtr->Start;
                    aspRetSolution.pPtr->AddVirtualPathingNode(start);
                    aspRetSolution.pPtr->AddVirtualPathingNode(start);
                    FUN_14249cb80(aspRetSolution.pPtr, 0, 1);
                    aspRetSolution.pPtr->AddPathingNode(start, DAT_145c08da0);
                    aspRetSolution.pPtr->AddPathingNode(start, DAT_145c08da0);
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1407994a0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
