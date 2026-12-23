// src/f4staging/f4blk_142490000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"
#include "NiRefObject.h"

// @f4 0x142495430
namespace f4m_142495430 {
struct BSNavmesh;

// src: PDB 1.10.155 (BSFastNavmeshTriHandle)
struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

// src: PDB 1.10.155 (BSFastNavmeshEdgeHandle)
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;
};

// src: PDB 1.10.155 (BSFastNavmeshEdgeLocation)
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;

};

// src: PDB 1.10.155 (FindMatchingEdgeFunctorUseHandles and NullEdgeTraversalFunctor are both empty
// policies; one stand-in object serves both parameters).
struct EdgeRaycastPolicy {};

class BSNavmeshRaycast {
public:
    BSNavmeshRaycast(const BSFastNavmeshEdgeLocation& start, const NiPoint3& end)
        : Start(start), End(end)
    {}

private:
    const BSFastNavmeshEdgeLocation& Start;
    const NiPoint3& End;
};

bool FUN_14001c290(const BSNavmeshRaycast& raycast, const EdgeRaycastPolicy& match,
                   const EdgeRaycastPolicy& traverse, BSFastNavmeshEdgeLocation& location);

namespace {

// src: PDB 1.10.155 (TripleCheckRayData)
struct TripleCheckRayData {
    BSFastNavmeshEdgeLocation StartLocation;
    NiPoint3 UnitEdgeVector;
    NiPoint3 UnitPerpVector;
    float fActorRadius;
};

inline void CopyPoint(NiPoint3& point, const NiPoint3& source)
{
    point.x = source.x;
    point.y = source.y;
    point.z = source.z;
}

inline void ScalePoint(NiPoint3& point, float scale)
{
    point.x *= scale;
    point.y *= scale;
    point.z *= scale;
}

inline void AddPoint(NiPoint3& point, const NiPoint3& offset)
{
    point.x += offset.x;
    point.y += offset.y;
    point.z += offset.z;
}

inline void SubtractPoint(NiPoint3& point, const NiPoint3& offset)
{
    point.x -= offset.x;
    point.y -= offset.y;
    point.z -= offset.z;
}

// src: PC_PDB_2019 0x142495430
bool TripleCheckRayFromEdge(const TripleCheckRayData& arInData,
                           BSFastNavmeshEdgeLocation& arOutLocation)
{
    EdgeRaycastPolicy policy;
    BSFastNavmeshEdgeLocation hcenterLocation;
    BSFastNavmeshEdgeLocation hignore;
    BSFastNavmeshEdgeLocation hleftEdgeLocation;
    BSFastNavmeshEdgeLocation hrightEdgeLocation;

    // Q14: the point arithmetic is staged through these helpers in the order the game keeps it.
    NiPoint3 centerPoint = arInData.UnitPerpVector;
    ScalePoint(centerPoint, arInData.fActorRadius);
    AddPoint(centerPoint, arInData.StartLocation.Location);
    bool passed = FUN_14001c290(BSNavmeshRaycast(arInData.StartLocation, centerPoint),
                                  policy, policy, hcenterLocation);
    if (passed) {
        NiPoint3 centerCheckPoint = arInData.UnitPerpVector;
        ScalePoint(centerCheckPoint, arInData.fActorRadius);
        AddPoint(centerCheckPoint, centerPoint);
        passed = FUN_14001c290(BSNavmeshRaycast(hcenterLocation, centerCheckPoint),
                              policy, policy, hignore);
        if (passed) {
            NiPoint3 across = arInData.UnitEdgeVector;
            ScalePoint(across, arInData.fActorRadius);
            NiPoint3 leftEdgePoint;
            CopyPoint(leftEdgePoint, arInData.StartLocation.Location);
            SubtractPoint(leftEdgePoint, across);
            NiPoint3 rightEdgePoint;
            CopyPoint(rightEdgePoint, arInData.StartLocation.Location);
            AddPoint(rightEdgePoint, across);
            {
                BSNavmeshRaycast castToRight(arInData.StartLocation, rightEdgePoint);
                BSNavmeshRaycast castToLeft(arInData.StartLocation, leftEdgePoint);
                passed = FUN_14001c290(castToLeft, policy, policy, hleftEdgeLocation) &&
                         FUN_14001c290(castToRight, policy, policy, hrightEdgeLocation);
            }
            if (passed)

            {
                hleftEdgeLocation.iEdgeIndex = -1;
                hrightEdgeLocation.iEdgeIndex = -1;
                NiPoint3 leftPoint;
                CopyPoint(leftPoint, arInData.UnitPerpVector);
                ScalePoint(leftPoint, arInData.fActorRadius * 1.5f);
                AddPoint(leftPoint, leftEdgePoint);
                NiPoint3 rightPoint;
                CopyPoint(rightPoint, arInData.UnitPerpVector);
                ScalePoint(rightPoint, arInData.fActorRadius * 1.5f);
                AddPoint(rightPoint, rightEdgePoint);
                BSNavmeshRaycast rightCast(hrightEdgeLocation, rightPoint);
                BSNavmeshRaycast leftCast(hleftEdgeLocation, leftPoint);
                passed = FUN_14001c290(leftCast, policy, policy, hignore) &&
                         FUN_14001c290(rightCast, policy, policy, hignore);
                if (passed)
                {
                    arOutLocation.pNavMesh = hcenterLocation.pNavMesh;
                    arOutLocation.usTriangle = hcenterLocation.usTriangle;
                    arOutLocation.iEdgeIndex = hcenterLocation.iEdgeIndex;
                    CopyPoint(arOutLocation.Location, hcenterLocation.Location);
                }
            }
        }
    }
    return passed;
}

}  // namespace
}   // namespace f4m_142495430

// @f4 0x1424957a0
namespace f4m_1424957a0 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int FUN_1424957a0(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_1424957a0

// @f4 0x142495810
namespace f4m_142495810 {
struct NiPoint3_142495810
{
    float x, y, z;
};

struct BSFastNavmeshEdgeLocation
{
    void* pNavmesh;                  // 0x00
    uint16_t edgeIndex;              // 0x08
    uint8_t pad0A[6];                // 0x0a
    uint32_t flags;                  // 0x10
    uint8_t pad14[4];                // 0x14
    float positionX;                 // 0x18
    float positionY;                 // 0x1c
    float positionZ;                 // 0x20
    uint8_t pad24[4];                // 0x24
};

class BSScrapArrayAllocator
{
public:
    void* heap;                      // 0x00
    BSFastNavmeshEdgeLocation* data; // 0x08
    uint32_t capacity;               // 0x10
};

class ScrapArray_142495810 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;               // 0x18
};

uint32_t FUN_142495810(ScrapArray_142495810* array, void* owner, uint16_t kind, int flags, NiPoint3_142495810 pos)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(BSFastNavmeshEdgeLocation));
    if (index != 0xffffffffu) {
        float x = pos.x;
        float y = pos.y;
        float z = pos.z;
        BSFastNavmeshEdgeLocation* element = array->data + index;
        if (element) {
            element->pNavmesh = owner;
            element->edgeIndex = kind;
            element->flags = flags;
            float* position = &element->positionX;
            position[0] = x;
            position[1] = y;
            position[2] = z;
        }
    }
    return index;
}
}   // namespace f4m_142495810

// @f4 0x1424958c0
namespace f4m_1424958c0 {
struct NiPoint3
{
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};

struct BSFastNavmeshTriHandle
{
    uint64_t cell;              // 0x00
    uint16_t tri;               // 0x08
    char pad0a[6];
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& o) : cell(o.cell), tri(o.tri) {}
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    int iEdgeIndex;             // 0x10
    int pad14;
    BSFastNavmeshEdgeHandle() {}
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& o) : BSFastNavmeshTriHandle(o), iEdgeIndex(o.iEdgeIndex) {}
};

struct BSFastNavmeshEdgeLocation
{
    BSFastNavmeshEdgeLocation(const BSFastNavmeshEdgeHandle& h, const NiPoint3& p) : handle(h), position(p) {}
    BSFastNavmeshEdgeHandle handle;     // 0x00
    NiPoint3 position;                  // 0x18
};

class BSScrapArrayAllocator
{
public:
    void* heap;                 // 0x00
    BSFastNavmeshEdgeLocation* data;    // 0x08
    uint32_t capacity;          // 0x10
};

template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
    template <class P1, class P2>
    uint32_t Add(P1 aP0, P2 aP1);

    BSTArrayBase base;          // 0x18
};

// src: PC_PDB_2019 0x1424958c0
template <class T, class Allocator>
template <class P1, class P2>
uint32_t BSTArray<T, Allocator>::Add(P1 aP0, P2 aP1)
{
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, this->capacity, sizeof(T));
    if (index != 0xffffffff)
    {
        NiPoint3 pos(aP1);
        T value(aP0, pos);
        new (&this->data[index]) T(value);
    }
    return index;
}

template uint32_t BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>::Add<BSFastNavmeshEdgeHandle, NiPoint3>(BSFastNavmeshEdgeHandle, NiPoint3);
}   // namespace f4m_1424958c0

// @f4 0x142495970
namespace f4m_142495970 {
struct Object;

struct Member90_Object
{
	char data[0x10];
};

struct Object
{
	char pad00[0x90];
	Member90_Object k90;
	unsigned int ua0;
};

void FUN_1424959e0(unsigned __int64, void*);

unsigned int FUN_142495970(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_1424959e0(auiArg1, &apThis->k90);
	return apThis->ua0 - 1;
}
}   // namespace f4m_142495970

// @f4 0x1424959a0
namespace f4m_1424959a0 {
struct BSFastNavmeshEdgeLocation;  // BSFastNavmeshEdgeLocation
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>
struct BSFastNavmeshEdgeLocationArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    
};

// Grows the block so that count more items fit.  src: modding community (Buffout 4 PDB)
void AllocateSufficient(BSFastNavmeshEdgeLocationArrayScrap& array, uint32_t count)
{
    uint32_t needed = array.size + count;
    if (needed > array.capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array);
        FUN_141b10f40(array, allocator, array.capacity, needed, 40  /* sizeof(BSFastNavmeshEdgeLocation) */);
    }
}
}   // namespace f4m_1424959a0

// @f4 0x142495ae0
namespace f4m_142495ae0 {
// A point or vector in game space.  src: modding community (Buffout 4 PDB)
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& other) const { return NiPoint3(x + other.x, y + other.y, z + other.z); }
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    float x;
    float y;
    float z;
};

// One navmesh triangle: its three vertex indices and the triangles across its three edges.
struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t neighbours[3];
    uint32_t flags;
    uint32_t coverFlags;
    uint32_t extraInfo;
};

struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSFastNavmeshEdgeHandle;

// The kind of extra information an edge carries; -1 when it has none.  src: modding community (Buffout 4 PDB)
enum EDGE_EXTRA_INFO_TYPE {
    EDGE_EXTRA_INFO_NONE = -1
};

// A navmesh of one cell.  src: RTTI
class BSNavmesh : public NiRefObject {
public:
    // BSNavmesh::FindExitEdge  // src: modding community (Buffout 4 PDB)
    int FUN_1424b46f0(uint16_t triangle, NiPoint3& from, NiPoint3& to, NiPoint3& exitPoint);
    // BSNavmesh::GetEdgeVertices  // src: modding community (Buffout 4 PDB)
    bool FUN_1424aedf0(uint16_t triangle, int edge, NiPoint3* start, NiPoint3* end);
    // BSNavmesh::ComputeTriangleZForLocation  // src: modding community (Buffout 4 PDB)
    bool FUN_1424b3360(uint16_t triangle, NiPoint3& location, float& z);
    // BSNavmesh::GetEdgeType  // src: modding community (Buffout 4 PDB)
    static EDGE_EXTRA_INFO_TYPE FUN_1424af6b0(BSFastNavmeshEdgeHandle& edge);
    // BSNavmesh::GetMatchingEdge  // src: modding community (Buffout 4 PDB)
    static bool FUN_1424af450(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge);

    BSNavmeshVertexArray vertices;
    BSNavmeshTriangleArray triangles;
};

// A triangle of a navmesh.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : navmesh(other.navmesh), triangle(other.triangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& other)
    {
        navmesh = other.navmesh;
        triangle = other.triangle;
        return *this;
    }

    BSNavmesh* navmesh;
    uint16_t triangle;
};

// One edge (0-2) of a navmesh triangle.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
};

// An edge and a point on it.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 location;
};

namespace BSNavmeshMath {
// BSNavmeshMath::LineSegmentToLine2DIntersection  // src: modding community (Buffout 4 PDB)
bool FUN_1424c75f0(NiPoint3& segmentStart, NiPoint3& segmentEnd, NiPoint3& lineStart, NiPoint3& lineEnd, float& t);
}

// Finds the matching edge of the neighbouring triangle through the edge handles.  src: modding community (Buffout 4 PDB)
struct FindMatchingEdgeFunctorUseHandles {
    bool operator()(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge)
    {
        return BSNavmesh::FUN_1424af450(edge, matchingEdge);
    }
};

// Finds the matching edge of the neighbouring triangle, keeping smart pointers to the navmeshes.
// src: modding community (Buffout 4 PDB)
struct FindMatchingEdgeFunctorKeepSmartPointers {
    bool operator()(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge)
    {
        return FUN_14249a160(edge, matchingEdge);
    }

    // FindMatchingEdgeFunctorKeepSmartPointers::operator()  // src: modding community (Buffout 4 PDB)
    bool FUN_14249a160(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge);
};

// A ray along a navmesh, from a location on it to a point.  src: modding community (Buffout 4 PDB)
class BSNavmeshRaycast {
public:
    // BSNavmeshRaycast::Cast  // src: modding community (Buffout 4 PDB)
    template <class MatchEdgeFunctor, class TraversalFunctor>
    bool Cast(MatchEdgeFunctor& matchEdge, TraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result);

    BSFastNavmeshEdgeLocation* start;
    NiPoint3* end;
};

// How far past an edge the ray steps into the next triangle, as a fraction of the way to its centre.
extern const float DAT_14302e784;

// Walks the ray from triangle to triangle until it reaches the end point, a closed edge, or the step limit; result
// gets the last edge reached (or the end point, with its height on the navmesh, when the walk succeeds).
template <class MatchEdgeFunctor, class TraversalFunctor>
bool BSNavmeshRaycast::Cast(MatchEdgeFunctor& matchEdge, TraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result)
{
    bool success = start->navmesh != NULL;
    if (success) {
        NiPoint3 position = start->location;
        NiPoint3 target = *end;
        BSFastNavmeshEdgeLocation current = *start;
        uint32_t steps = 0;
        do {
            current.edge = current.navmesh->FUN_1424b46f0(current.triangle, position, target, current.location);
            if (current.edge == -1) {
                break;
            }
            success = ++steps < 1000;
            if (!success) {
                break;
            }
            EDGE_EXTRA_INFO_TYPE edgeType = BSNavmesh::FUN_1424af6b0(current);
            BSFastNavmeshEdgeHandle next;
            success = matchEdge(current, next) && canTraverse(current, next, edgeType);
            if (!success) {
                break;
            }
            if (edgeType != EDGE_EXTRA_INFO_NONE) {
                NiPoint3 edgeStart;
                NiPoint3 edgeEnd;
                success = next.navmesh->FUN_1424aedf0(next.triangle, next.edge, &edgeStart, &edgeEnd);
                if (!success) {
                    break;
                }
                float t = 0.5f;
                BSNavmeshMath::FUN_1424c75f0(edgeStart, edgeEnd, position, target, t);
                if (t > 1.0f) {
                    t = 1.0f;
                } else if (!(t >= 0.0f)) {
                    t = 0.0f;
                }
                position = edgeStart + (edgeEnd - edgeStart) * t;

                // Step slightly into the new triangle, toward its centre.
                BSNavmeshTriangle& triangle = static_cast<BSNavmeshTriangle*>(next.navmesh->triangles.data)[next.triangle];
                NiPoint3* vertices = static_cast<NiPoint3*>(next.navmesh->vertices.data);
                NiPoint3 centre = vertices[triangle.vertices[0]];
                centre += vertices[triangle.vertices[1]];
                centre += vertices[triangle.vertices[2]];
                centre *= 0.333333f;
                position += (centre - position) * DAT_14302e784;

                // When the end point is behind the edge, the walk ends here.
                NiPoint3 edgeDirection = edgeEnd - edgeStart;
                NiPoint3 toTarget = target - position;
                if (!(toTarget.y * edgeDirection.x - toTarget.x * edgeDirection.y > 0.0f)) {
                    target = position;
                }
            }
            static_cast<BSFastNavmeshEdgeHandle&>(current) = next;
        } while (current.edge != -1);

        result = current;
        if (success) {
            result.edge = -1;
            float z = target.z;
            current.navmesh->FUN_1424b3360(current.triangle, target, z);
            result.location.x = target.x;
            result.location.y = target.y;
            result.location.z = z;
        }
    }
    return success;
}

template bool BSNavmeshRaycast::Cast<FindMatchingEdgeFunctorKeepSmartPointers, bool(BSFastNavmeshEdgeLocation&, BSFastNavmeshEdgeHandle&, EDGE_EXTRA_INFO_TYPE)>(
    FindMatchingEdgeFunctorKeepSmartPointers& matchEdge, bool(&canTraverse)(BSFastNavmeshEdgeLocation&, BSFastNavmeshEdgeHandle&, EDGE_EXTRA_INFO_TYPE), BSFastNavmeshEdgeLocation& result);
}   // namespace f4m_142495ae0
