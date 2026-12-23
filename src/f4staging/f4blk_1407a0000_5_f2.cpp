// src/f4staging/f4blk_1407a0000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <math.h>

// @f4 0x1407a5bf0
namespace f4m_1407a5bf0 {
class BSNavmeshInfo;
class BSPathingCell;
class BSPathingRequest;

struct NiPoint3 {
    float x, y, z;
    NiPoint3() throw() {}
    NiPoint3(float ax, float ay, float az) throw() : x(ax), y(ay), z(az) {}
    NiPoint3(const NiPoint3& o) throw() : x(o.x), y(o.y), z(o.z) {}
    NiPoint3& operator=(const NiPoint3& o) throw() { x = o.x; y = o.y; z = o.z; return *this; }
    NiPoint3 operator-(const NiPoint3& o) const throw() { return NiPoint3(x - o.x, y - o.y, z - o.z); }
    NiPoint3 operator+(const NiPoint3& o) const throw() { return NiPoint3(x + o.x, y + o.y, z + o.z); }
    NiPoint3 operator*(float s) const throw() { return NiPoint3(x * s, y * s, z * s); }
    NiPoint3& operator+=(const NiPoint3& o) throw() { x += o.x; y += o.y; z += o.z; return *this; }
    NiPoint3& operator*=(float s) throw() { x *= s; y *= s; z *= s; return *this; }
    float SqrLength() const throw() { return x * x + y * y + z * z; }
    float Length() const throw() { return sqrtf(x * x + y * y + z * z); }
    __forceinline float Unitize() throw() {
        float length = Length();
        if (length > 1e-6f) {
            float inv = 1.0f / length;
            x *= inv;
            y *= inv;
            z *= inv;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
            length = 0.0f;
        }
        return length;
    }
};

extern BSNavmeshInfo* FUN_1424acdf0(const class BSNavmesh*) throw();

class BSNavmesh {
public:
    virtual ~BSNavmesh() throw();
    void DeleteThis() throw() { delete this; }
    BSNavmeshInfo* QNavmeshInfo() const throw() { return FUN_1424acdf0(this); }
    volatile long refCount;
    NiPoint3* vertices;
    char pad[0x10];
    struct Triangle {
        uint16_t vertex[3];
        char rest[18];
    }* triangles;
};

template <class T>
struct BSTSmartPointer {
    T* ptr;
    BSTSmartPointer() throw() : ptr(0) {}
    BSTSmartPointer(T* p) throw() : ptr(p) {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }
    ~BSTSmartPointer() throw() {
        T* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->DeleteThis();
    }
    T* operator->() const throw() { return ptr; }
    T& operator*() const throw() { return *ptr; }
    operator T*() const throw() { return ptr; }
};

struct BSFastNavmeshTriLocation {
    BSNavmesh* navmesh;
    uint16_t triangle;
    char pad0[6];
    NiPoint3 center;
    unsigned pad;
    BSFastNavmeshTriLocation() throw() {}
    __forceinline BSFastNavmeshTriLocation(BSNavmesh* m, uint16_t t) throw() : navmesh(m), triangle(t) {
        const BSNavmesh::Triangle& tri = navmesh->triangles[triangle];
        const NiPoint3* verts = navmesh->vertices;
        NiPoint3 sum = verts[tri.vertex[0]];
        sum += verts[tri.vertex[1]];
        sum += verts[tri.vertex[2]];
        sum *= 0.333333f;
        center = sum;
    }
};

struct BSFastNavmeshEdgeHandle {
    char data[0x18];
};

class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
};

extern void FUN_141b10d00(BSTArrayBase*) throw();
extern bool FUN_141b10d50(BSTArrayBase*, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>&, unsigned, unsigned) throw();
extern void FUN_141b10fc0(BSTArrayBase*) throw();
extern void FUN_141b114b0(BSScrapArrayAllocator*) throw();

struct BSScrapArrayStorage {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
    BSScrapArrayStorage() throw() {
        allocator.allocator = 0;
        allocator.data = 0;
        allocator.capacity = 0;
        FUN_141b10d00(&base);
    }
    ~BSScrapArrayStorage() throw() {
        if (allocator.data) {
            FUN_141b114b0(&allocator);
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }
};

template <class T>
struct BSScrapArray : BSScrapArrayStorage {
    BSScrapArray() throw() {}
    explicit BSScrapArray(unsigned reserve) throw() {
        base.size = 0;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        FUN_141b10d50(&base, functor, reserve, sizeof(T));
    }
    bool empty() const throw() { return base.size == 0; }
    T& back() throw() { return static_cast<T*>(allocator.data)[base.size - 1]; }
};

struct FindTriangleForLocationFilter {
    virtual bool Accept() throw();
    ~FindTriangleForLocationFilter() throw() {}
    float distance;
    float height;
};

struct FindTriangleForLocationTraversableFilter;
extern void FUN_14248c5c0(FindTriangleForLocationTraversableFilter*, unsigned char, float, float) throw();

struct FindTriangleForLocationTraversableFilter : FindTriangleForLocationFilter {
    FindTriangleForLocationTraversableFilter(unsigned char traversal, float a, float b) throw();
    unsigned char flags;
};

struct BSPathingLocation;
extern void FUN_142489110(BSPathingLocation*, const NiPoint3&, const BSPathingLocation&) throw();
extern void FUN_1424891c0(BSPathingLocation*) throw();
extern bool FUN_142489fb0(BSPathingLocation*, FindTriangleForLocationFilter&) throw();
extern bool FUN_1424898f0(const BSPathingLocation*, BSTSmartPointer<BSNavmesh>&, uint16_t&) throw();
extern const BSTSmartPointer<BSPathingCell>& FUN_142489a50(const BSPathingLocation*) throw();
extern bool FUN_142489ab0(BSPathingLocation*, FindTriangleForLocationFilter&) throw();

struct BSPathingLocation {
    NiPoint3 point;
    char pad0[0x1e];
    uint8_t flagsA;
    uint8_t flagsB;
    char pad1[4];
    BSPathingLocation(const NiPoint3& p, const BSPathingLocation& o) throw() { FUN_142489110(this, p, o); }
    ~BSPathingLocation() throw() { FUN_1424891c0(this); }
};

class PathingRequestOptimalLocation {
public:
    virtual ~PathingRequestOptimalLocation() throw();
    void DeleteThis() throw() { delete this; }
    volatile long refCount;
    unsigned pad;
    BSPathingLocation start;
    char pad0[0x18];
    BSPathingLocation goal;
    char pad1[0x54];
    unsigned char traversal;
    char pad2[0x63];
    float innerRadius;
    float outerRadius;
    float minDistance;
    float maxDistance;
};

struct VirtualNodeArray {
    char data[0x88];
};
extern unsigned FUN_14079af50(VirtualNodeArray*, NiPoint3, const BSNavmeshInfo*) throw();

class BSPathingSolution {
public:
    char pad0[8];
    VirtualNodeArray virtualNodes;
};

extern void FUN_142494ca0(struct ExpiredNavmeshesAutoReadLock*) throw();
extern void FUN_142494cd0(struct ExpiredNavmeshesAutoReadLock*) throw();

struct ExpiredNavmeshesAutoReadLock {
    ExpiredNavmeshesAutoReadLock() throw() { FUN_142494ca0(this); }
    ~ExpiredNavmeshesAutoReadLock() throw() { FUN_142494cd0(this); }
    char data;
};

struct NavMeshSearchNode {
    void* link;
    BSFastNavmeshTriLocation location;
};

class NavMeshSearchMaxCost;
extern void FUN_14078c1b0(NavMeshSearchMaxCost*, PathingRequestOptimalLocation&, const BSScrapArray<const BSNavmeshInfo*>&, const BSScrapArray<BSFastNavmeshEdgeHandle>&) throw();
extern void FUN_14078c230(NavMeshSearchMaxCost*) throw();
extern bool FUN_14078c250(NavMeshSearchMaxCost*, const BSFastNavmeshTriLocation&, BSPathingLocation&, BSScrapArray<BSFastNavmeshTriLocation>&, BSScrapArray<BSFastNavmeshEdgeHandle>&) throw();

class NavMeshSearchMaxCost {
public:
    NavMeshSearchMaxCost(PathingRequestOptimalLocation& request, const BSScrapArray<const BSNavmeshInfo*>& infos, const BSScrapArray<BSFastNavmeshEdgeHandle>& ignore) throw() { FUN_14078c1b0(this, request, infos, ignore); }
    ~NavMeshSearchMaxCost() throw() { FUN_14078c230(this); }
    char pad0[0x110];
    NavMeshSearchNode* closestNode;
    char pad1[0xb8];
    float maxCost;
    char pad2[0xc];
};

class Pathing;
extern bool FUN_140768b20(Pathing*, const BSTSmartPointer<BSPathingCell>&, const NiPoint3&, NiPoint3&) throw();
extern Pathing* DAT_1458cd038;

class BSNavmeshInfoMap {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void GetNavmeshInfosInRange(const BSPathingLocation&, float, BSScrapArray<const BSNavmeshInfo*>&) throw();
    void FindInfos(const BSPathingLocation& location, float range, BSScrapArray<const BSNavmeshInfo*>& infos) throw() { GetNavmeshInfosInRange(location, range, infos); }
};
extern BSNavmeshInfoMap* DAT_145a060e0;

class BSPathing;
extern void FUN_14249cb80(BSPathingSolution*, int, int) throw();
extern bool FUN_142492800(const BSPathing*, PathingRequestOptimalLocation&, BSPathingSolution&, const NiPoint3&, const NiPoint3&, const BSScrapArray<BSFastNavmeshTriLocation>&, const BSScrapArray<BSFastNavmeshEdgeHandle>&) throw();
extern bool FUN_14248cb50(BSPathing*, const BSTSmartPointer<PathingRequestOptimalLocation>&, const BSTSmartPointer<BSPathingSolution>&) throw();
extern BSPathing* DAT_1458ceb18;

namespace PathBuilderOptimalLocation {

// src: PC_PDB_2019 0x1407a5bf0
bool BuildOptimalLocationPath(const BSTSmartPointer<PathingRequestOptimalLocation>& aspRequest, const BSTSmartPointer<BSPathingSolution>& aspSolution)
{
    bool result = false;
    FindTriangleForLocationTraversableFilter filter(aspRequest->traversal, 0.0f, 64.0f);
    if (FUN_142489fb0(&aspRequest->start, filter)) {
        uint16_t ustri = 0xffff;
        BSTSmartPointer<BSNavmesh> spNavMesh;
        if (FUN_1424898f0(&aspRequest->start, spNavMesh, ustri)) {
            NiPoint3 goal = aspRequest->goal.point;
            float radius = (aspRequest->innerRadius + aspRequest->outerRadius) * 0.5f;
            NiPoint3 start = aspRequest->start.point;
                NiPoint3 direction = goal - start;
            float distance = direction.Unitize();
            Pathing* pathing = DAT_1458cd038;
            NiPoint3 optimalLocation = goal - direction * radius;
            float range = fabsf(radius - distance);
            NiPoint3 newOptimalLocation;
            if (FUN_140768b20(pathing, FUN_142489a50(&aspRequest->start), optimalLocation, newOptimalLocation)
                && (newOptimalLocation - optimalLocation).SqrLength() <= range * range) {
                ExpiredNavmeshesAutoReadLock lockNavmeshes;
                BSPathingLocation optimalPathingLocation(newOptimalLocation, aspRequest->start);
                BSFastNavmeshTriLocation startNode(spNavMesh, ustri);
                NiPoint3 startLocation = aspRequest->start.point;
                FindTriangleForLocationTraversableFilter filter2(aspRequest->traversal, 0.0f, 64.0f);
                if (!FUN_142489ab0(&optimalPathingLocation, filter2))
                    optimalPathingLocation.flagsA |= 2;
                BSScrapArray<const BSNavmeshInfo*> infos;
                range *= 2.0f;
                DAT_145a060e0->FindInfos(optimalPathingLocation, range, infos);
                BSScrapArray<BSFastNavmeshEdgeHandle> ignoreBadNodes;
                NavMeshSearchMaxCost search(*aspRequest, infos, ignoreBadNodes);
                BSScrapArray<BSFastNavmeshTriLocation> nodes(32);
                BSScrapArray<BSFastNavmeshEdgeHandle> links(32);
                search.maxCost = range;
                BSFastNavmeshTriLocation endNode;
                NiPoint3 endLocation;
                bool found = true;
                if (FUN_14078c250(&search, startNode, optimalPathingLocation, nodes, links)) {
                    const BSFastNavmeshTriLocation& last = nodes.back();
                    endNode.navmesh = last.navmesh;
                    endNode.center = last.center;
                    if ((optimalPathingLocation.flagsA & 2) > 0)
                        endLocation = endNode.center;
                    else
                        endLocation = newOptimalLocation;
                } else if (!nodes.empty()) {
                    const BSFastNavmeshTriLocation& closest = search.closestNode->location;
                    endNode.navmesh = closest.navmesh;
                    endNode.center = closest.center;
                    endLocation = endNode.center;
                } else {
                    found = false;
                    if (distance > aspRequest->maxDistance) {
                        BSTSmartPointer<PathingRequestOptimalLocation> spRequest(aspRequest.ptr);
                        result = FUN_14248cb50(DAT_1458ceb18, spRequest, aspSolution);
                    }
                }
                if (found) {
                    float minDistance = aspRequest->minDistance;
                    float maxDistance = aspRequest->maxDistance;
                    float distanceSqr = (endLocation - goal).SqrLength();
                    if (distanceSqr >= minDistance * minDistance && distanceSqr <= maxDistance * maxDistance) {
                        BSPathingSolution* solution = aspSolution.ptr;
                        const BSNavmeshInfo* startInfo = startNode.navmesh->QNavmeshInfo();
                        FUN_14079af50(&solution->virtualNodes, startLocation, startInfo);
                        solution = aspSolution.ptr;
                        const BSNavmeshInfo* endInfo = endNode.navmesh->QNavmeshInfo();
                        FUN_14079af50(&solution->virtualNodes, endLocation, endInfo);
                        FUN_14249cb80(aspSolution.ptr, 0, 1);
                        result = FUN_142492800(DAT_1458ceb18, *aspRequest, *aspSolution, startLocation, endLocation, nodes, links);
                    }
                }
            }
        }
    }
    return result;
}
}
}   // namespace f4m_1407a5bf0
