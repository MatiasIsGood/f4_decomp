// src/f4staging/f4blk_1410b0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x1410bc0c0
namespace f4m_1410bc0c0 {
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

// The standard rules of combat pathing for crossing navmesh edges.  src: modding community (Buffout 4 PDB)
class CombatPathingSearchPolicyStandard {
public:
    // CombatPathingSearchPolicyStandard::CanCrossEdge  // src: modding community (Buffout 4 PDB)
    bool FUN_1411ec800(BSFastNavmeshEdgeHandle& from, BSFastNavmeshEdgeHandle& to);
};

namespace CombatNavmeshUtilities {
// Line of sight along a straight path: the edge must be crossable by the standard pathing rules, and not of extra-info
// type 1 or 2.  src: modding community (Buffout 4 PDB)
struct CheckStraightPathLineOfSightFilter {
    bool operator()(BSFastNavmeshEdgeLocation& from, BSFastNavmeshEdgeHandle& to, EDGE_EXTRA_INFO_TYPE edgeType)
    {
        return searchPolicy.FUN_1411ec800(from, to) && edgeType != 1 && edgeType != 2;
    }

    CombatPathingSearchPolicyStandard searchPolicy;
};
}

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

template bool BSNavmeshRaycast::Cast<FindMatchingEdgeFunctorUseHandles, CombatNavmeshUtilities::CheckStraightPathLineOfSightFilter>(
    FindMatchingEdgeFunctorUseHandles& matchEdge, CombatNavmeshUtilities::CheckStraightPathLineOfSightFilter& canTraverse, BSFastNavmeshEdgeLocation& result);
}   // namespace f4m_1410bc0c0

// @f4 0x1410bc550
namespace f4m_1410bc550 {
void  FUN_14040bcb0(void* reference, NiPoint3* position); // fills the reference's position (callers give it 24 bytes)
float FUN_140390da0(const NiPoint3* a, const NiPoint3* b); // distance

// src: reasoned (a float result with a type word)
struct FloatResult_1410bc550
{
    FloatResult_1410bc550(float v)
    {
        type = 0;
        value = v;
    }

    float    value; // 0x00
    uint32_t type;  // 0x04
};

// The distance between the two references.
FloatResult_1410bc550 FUN_1410bc550(void* const* a, void* const* b)
{
    void* second = *b;
    NiPoint3 pa[2];
    FUN_14040bcb0(*a, pa);
    NiPoint3 pb[2];
    FUN_14040bcb0(second, pb);
    return FloatResult_1410bc550(FUN_140390da0(pa, pb));
}
}   // namespace f4m_1410bc550

// @f4 0x1410bc660
namespace f4m_1410bc660 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}
    NiPoint3& operator=(const NiPoint3& kPt) { x = kPt.x; y = kPt.y; z = kPt.z; return *this; }
};

struct BSNavmeshTriangle {
    uint64_t unk00, unk08;
    uint32_t unk10;
    uint8_t ucFlags;
    uint8_t unk15, unk16, unk17;
};

class BSNavmesh {
public:
    bool ComputeTriangleZForLocation(unsigned short usTriangle, const NiPoint3& arLocation, float& arZ) const;

    uint64_t unk00, unk08, unk10, unk18, unk20;
    BSNavmeshTriangle* pTriangles;
};

struct BSNavmeshInfo {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    BSNavmesh* pNavmesh;
};

struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavmesh;
    unsigned short usTriangle;

    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(BSNavmesh* apNavmesh, unsigned short ausTriangle)
        : pNavmesh(apNavmesh), usTriangle(ausTriangle) {}
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;

    BSFastNavmeshEdgeHandle() {}
    BSFastNavmeshEdgeHandle(BSNavmesh* apNavmesh, unsigned short ausTriangle, int aiEdge)
        : BSFastNavmeshTriHandle(apNavmesh, ausTriangle), iEdgeIndex(aiEdge) {}
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;

    BSFastNavmeshEdgeLocation() {}
    BSFastNavmeshEdgeLocation(BSNavmesh* apNavmesh, unsigned short ausTriangle, int aiEdge, const NiPoint3& arLoc)
        : BSFastNavmeshEdgeHandle(apNavmesh, ausTriangle, aiEdge), Location(arLoc) {}
};

class BSPathingCell;

class BSPathingLocation {
public:
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
};

class TES {
public:
    float GetWaterHeight(const NiPoint3& arPos);
};

extern TES* DAT_145aa4288;

namespace CombatNavmeshUtilities {
    struct CheckNavmeshLineOfSightFilter {};
}

class FindMatchingEdgeFunctorUseHandles {};

class BSNavmeshRaycast {
public:
    BSNavmeshRaycast(const BSFastNavmeshEdgeLocation& arStart, const NiPoint3& arEnd) : rStart(arStart), rEnd(arEnd) {}
    template<class Functor, class Filter>
    bool Cast(Functor& arFunctor, Filter& arFilter, BSFastNavmeshEdgeLocation& arEdge);

    const BSFastNavmeshEdgeLocation& rStart;
    const NiPoint3& rEnd;
};

namespace CombatNavmeshUtilities {
    template<class Filter>
    bool CheckNavmeshLineOfSight(BSPathingLocation& arStartLocation, const NiPoint3& arEndLocation, BSFastNavmeshEdgeLocation& arIntersectionEdgeLocation, const Filter& arFilter);

    // src: PC_PDB_2019 0x1410bc660
    template<>
    bool CheckNavmeshLineOfSight<CheckNavmeshLineOfSightFilter>(BSPathingLocation& arStartLocation, const NiPoint3& arEndLocation, BSFastNavmeshEdgeLocation& arIntersectionEdgeLocation, const CheckNavmeshLineOfSightFilter& arFilter)
    {
        BSFastNavmeshEdgeLocation startEdgeLocation(arStartLocation.pNavMesh->pNavmesh, arStartLocation.usTriangle, -1, arStartLocation.Location);
        FindMatchingEdgeFunctorUseHandles findMatchingEdgeFunctor;
        bool bHit = BSNavmeshRaycast(startEdgeLocation, arEndLocation).Cast(findMatchingEdgeFunctor, arFilter, arIntersectionEdgeLocation);
        BSNavmesh* pNavmesh = arIntersectionEdgeLocation.pNavmesh;
        if (pNavmesh->pTriangles[arIntersectionEdgeLocation.usTriangle].ucFlags & 4) {
            float fWater = DAT_145aa4288->GetWaterHeight(arIntersectionEdgeLocation.Location);
            float fZ = arEndLocation.z;
            if (fZ >= fWater)
                fZ = fWater;
            float fHeight = arIntersectionEdgeLocation.Location.z;
            if (!(fHeight > fZ))
                fHeight = fZ;
            arIntersectionEdgeLocation.Location.z = fHeight;
        } else if (!bHit) {
            pNavmesh->ComputeTriangleZForLocation(arIntersectionEdgeLocation.usTriangle, arIntersectionEdgeLocation.Location, arIntersectionEdgeLocation.Location.z);
        }
        return bHit;
    }
}
}   // namespace f4m_1410bc660

// @f4 0x1410bc810
namespace f4m_1410bc810 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}
    NiPoint3& operator=(const NiPoint3& kPt) { x = kPt.x; y = kPt.y; z = kPt.z; return *this; }
};

struct BSNavmeshTriangle {
    uint64_t unk00, unk08;
    uint32_t unk10;
    uint8_t ucFlags;
    uint8_t unk15, unk16, unk17;
};

class BSNavmesh {
public:
    bool ComputeTriangleZForLocation(unsigned short usTriangle, const NiPoint3& arLocation, float& arZ) const;

    uint64_t unk00, unk08, unk10, unk18, unk20;
    BSNavmeshTriangle* pTriangles;
};

struct BSNavmeshInfo {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    BSNavmesh* pNavmesh;
};

struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavmesh;
    unsigned short usTriangle;

    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(BSNavmesh* apNavmesh, unsigned short ausTriangle)
        : pNavmesh(apNavmesh), usTriangle(ausTriangle) {}
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;

    BSFastNavmeshEdgeHandle() {}
    BSFastNavmeshEdgeHandle(BSNavmesh* apNavmesh, unsigned short ausTriangle, int aiEdge)
        : BSFastNavmeshTriHandle(apNavmesh, ausTriangle), iEdgeIndex(aiEdge) {}
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;

    BSFastNavmeshEdgeLocation() {}
    BSFastNavmeshEdgeLocation(BSNavmesh* apNavmesh, unsigned short ausTriangle, int aiEdge, const NiPoint3& arLoc)
        : BSFastNavmeshEdgeHandle(apNavmesh, ausTriangle, aiEdge), Location(arLoc) {}
};

class BSPathingCell;

class BSPathingLocation {
public:
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
};

class TES {
public:
    float GetWaterHeight(const NiPoint3& arPos);
};

extern TES* DAT_145aa4288;

namespace CombatNavmeshUtilities {
    struct CheckPathingLineOfSightFilter {};
}

class FindMatchingEdgeFunctorUseHandles {};

class BSNavmeshRaycast {
public:
    BSNavmeshRaycast(const BSFastNavmeshEdgeLocation& arStart, const NiPoint3& arEnd) : rStart(arStart), rEnd(arEnd) {}
    template<class Functor, class Filter>
    bool Cast(Functor& arFunctor, Filter& arFilter, BSFastNavmeshEdgeLocation& arEdge);

    const BSFastNavmeshEdgeLocation& rStart;
    const NiPoint3& rEnd;
};

namespace CombatNavmeshUtilities {
    template<class Filter>
    bool CheckNavmeshLineOfSight(BSPathingLocation& arStartLocation, const NiPoint3& arEndLocation, BSFastNavmeshEdgeLocation& arIntersectionEdgeLocation, const Filter& arFilter);

    // src: PC_PDB_2019 0x1410bc810
    template<>
    bool CheckNavmeshLineOfSight<CheckPathingLineOfSightFilter>(BSPathingLocation& arStartLocation, const NiPoint3& arEndLocation, BSFastNavmeshEdgeLocation& arIntersectionEdgeLocation, const CheckPathingLineOfSightFilter& arFilter)
    {
        BSFastNavmeshEdgeLocation startEdgeLocation(arStartLocation.pNavMesh->pNavmesh, arStartLocation.usTriangle, -1, arStartLocation.Location);
        FindMatchingEdgeFunctorUseHandles findMatchingEdgeFunctor;
        bool bHit = BSNavmeshRaycast(startEdgeLocation, arEndLocation).Cast(findMatchingEdgeFunctor, arFilter, arIntersectionEdgeLocation);
        BSNavmesh* pNavmesh = arIntersectionEdgeLocation.pNavmesh;
        if (pNavmesh->pTriangles[arIntersectionEdgeLocation.usTriangle].ucFlags & 4) {
            float fWater = DAT_145aa4288->GetWaterHeight(arIntersectionEdgeLocation.Location);
            float fZ = arEndLocation.z;
            if (fZ >= fWater)
                fZ = fWater;
            float fHeight = arIntersectionEdgeLocation.Location.z;
            if (!(fHeight > fZ))
                fHeight = fZ;
            arIntersectionEdgeLocation.Location.z = fHeight;
        } else if (!bHit) {
            pNavmesh->ComputeTriangleZForLocation(arIntersectionEdgeLocation.usTriangle, arIntersectionEdgeLocation.Location, arIntersectionEdgeLocation.Location.z);
        }
        return bHit;
    }
}
}   // namespace f4m_1410bc810

// @f4 0x1410bc910
namespace f4m_1410bc910 {
struct PathPosition;
struct NavmeshInfo;
struct Navmesh;
struct NavmeshReference;
struct NavmeshQueryFilter;

struct Point3
{
    float x;
    float y;
    float z;
};

struct NavmeshQueryResult
{
    NavmeshInfo* meshInfo;
    uint16_t triangle;
    NavmeshReference* meshReference;
    Point3 point;
};

struct PathPosition
{
    Point3 point;
    Navmesh* mesh;
    NavmeshReference* reference;
    NavmeshReference* owner;
    uint16_t triangle;
    bool valid;
};

bool FUN_142489a90(const PathPosition* start);
bool FUN_142489a60(const PathPosition* start);
bool FUN_1410bc9c0(const PathPosition* start, const Point3* target, NavmeshQueryResult* result, const NavmeshQueryFilter* filter);
Navmesh* FUN_1424acdf0(NavmeshInfo* meshInfo);
PathPosition* FUN_1424890c0(PathPosition* position, const Point3* point, Navmesh* mesh, uint16_t triangle);
void FUN_1424891f0(PathPosition* output, const PathPosition* position);
void FUN_1424891c0(PathPosition* position);

bool FUN_1410bc910(const PathPosition* start, const Point3* target, PathPosition* output, const NavmeshQueryFilter* filter)
{
    if (FUN_142489a90(start) && FUN_142489a60(start))
    {
        NavmeshQueryResult result;
        const bool reachedTarget = FUN_1410bc9c0(start, target, &result, filter);
        Navmesh* mesh = FUN_1424acdf0(result.meshInfo);
        PathPosition position;
        FUN_1424891f0(output, FUN_1424890c0(&position, &result.point, mesh, result.triangle));
        FUN_1424891c0(&position);
        return reachedTarget;
    }

    FUN_1424891f0(output, start);
    return false;
}
}   // namespace f4m_1410bc910

// @f4 0x1410bc9c0
namespace f4m_1410bc9c0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}
    NiPoint3& operator=(const NiPoint3& kPt) { x = kPt.x; y = kPt.y; z = kPt.z; return *this; }
};

struct BSNavmeshTriangle {
    uint64_t unk00, unk08;
    uint32_t unk10;
    uint8_t ucFlags;
    uint8_t unk15, unk16, unk17;
};

class BSNavmesh {
public:
    bool ComputeTriangleZForLocation(unsigned short usTriangle, const NiPoint3& arLocation, float& arZ) const;

    uint64_t unk00, unk08, unk10, unk18, unk20;
    BSNavmeshTriangle* pTriangles;
};

struct BSNavmeshInfo {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    BSNavmesh* pNavmesh;
};

struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavmesh;
    unsigned short usTriangle;

    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(BSNavmesh* apNavmesh, unsigned short ausTriangle)
        : pNavmesh(apNavmesh), usTriangle(ausTriangle) {}
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;

    BSFastNavmeshEdgeHandle() {}
    BSFastNavmeshEdgeHandle(BSNavmesh* apNavmesh, unsigned short ausTriangle, int aiEdge)
        : BSFastNavmeshTriHandle(apNavmesh, ausTriangle), iEdgeIndex(aiEdge) {}
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;

    BSFastNavmeshEdgeLocation() {}
    BSFastNavmeshEdgeLocation(BSNavmesh* apNavmesh, unsigned short ausTriangle, int aiEdge, const NiPoint3& arLoc)
        : BSFastNavmeshEdgeHandle(apNavmesh, ausTriangle, aiEdge), Location(arLoc) {}
};

class BSPathingCell;

class BSPathingLocation {
public:
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
};

class TES {
public:
    float GetWaterHeight(const NiPoint3& arPos);
};

extern TES* DAT_145aa4288;

namespace CombatNavmeshUtilities {
    class CheckStraightPathLineOfSightFilter {};
}

class FindMatchingEdgeFunctorUseHandles {};

class BSNavmeshRaycast {
public:
    BSNavmeshRaycast(const BSFastNavmeshEdgeLocation& arStart, const NiPoint3& arEnd) : rStart(arStart), rEnd(arEnd) {}
    template<class Functor, class Filter>
    bool Cast(Functor& arFunctor, Filter& arFilter, BSFastNavmeshEdgeLocation& arEdge);

    const BSFastNavmeshEdgeLocation& rStart;
    const NiPoint3& rEnd;
};

namespace CombatNavmeshUtilities {
    template<class Filter>
    bool CheckNavmeshLineOfSight(BSPathingLocation& arStartLocation, const NiPoint3& arEndLocation, BSFastNavmeshEdgeLocation& arIntersectionEdgeLocation, const Filter& arFilter);

    // src: PC_PDB_2019 0x1410bc9c0
    template<>
    bool CheckNavmeshLineOfSight<CheckStraightPathLineOfSightFilter>(BSPathingLocation& arStartLocation, const NiPoint3& arEndLocation, BSFastNavmeshEdgeLocation& arIntersectionEdgeLocation, const CheckStraightPathLineOfSightFilter& arFilter)
    {
        BSFastNavmeshEdgeLocation startEdgeLocation(arStartLocation.pNavMesh->pNavmesh, arStartLocation.usTriangle, -1, arStartLocation.Location);
        FindMatchingEdgeFunctorUseHandles findMatchingEdgeFunctor;
        bool bHit = BSNavmeshRaycast(startEdgeLocation, arEndLocation).Cast(findMatchingEdgeFunctor, arFilter, arIntersectionEdgeLocation);
        BSNavmesh* pNavmesh = arIntersectionEdgeLocation.pNavmesh;
        if (pNavmesh->pTriangles[arIntersectionEdgeLocation.usTriangle].ucFlags & 4) {
            float fWater = DAT_145aa4288->GetWaterHeight(arIntersectionEdgeLocation.Location);
            float fZ = arEndLocation.z;
            if (fZ >= fWater)
                fZ = fWater;
            float fHeight = arIntersectionEdgeLocation.Location.z;
            if (!(fHeight > fZ))
                fHeight = fZ;
            arIntersectionEdgeLocation.Location.z = fHeight;
        } else if (!bHit) {
            pNavmesh->ComputeTriangleZForLocation(arIntersectionEdgeLocation.usTriangle, arIntersectionEdgeLocation.Location, arIntersectionEdgeLocation.Location.z);
        }
        return bHit;
    }
}
}   // namespace f4m_1410bc9c0

// @f4 0x1410bcac0
namespace f4m_1410bcac0 {
class ScrapHeap;
struct NavMeshInfo;
struct BSFastNavmeshTriangleHandle {
    const NavMeshInfo* mesh;
    unsigned short triangle;
    BSFastNavmeshTriangleHandle(const BSFastNavmeshTriangleHandle& other)
        : mesh(other.mesh), triangle(other.triangle) {}
};
struct BSFastNavmeshEdgeHandle {
    BSFastNavmeshTriangleHandle surface;
    unsigned edge;
};

template<class A, class B> struct BSTTuple {
    A first;
    B second;
    BSTTuple(const A& a, const B& b) : first(a), second(b) {}
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class A, class B>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, A aP0, B aP1);
};

template<class T, class Allocator>
template<class A, class B>
// src: PC_PDB_2019 0x1410bcac0
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, A aP0, B aP1)
{
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0, aP1);
}

template void BSTArray<BSTTuple<BSFastNavmeshEdgeHandle, float>, BSScrapArrayAllocator>::ConstructItems(
    unsigned, unsigned, BSFastNavmeshEdgeHandle, float);
}   // namespace f4m_1410bcac0

// @f4 0x1410bcbe0
namespace f4m_1410bcbe0 {
class ScrapHeap;
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};
namespace CombatMathUtilities {
class LineSegment {
public:
    NiPoint3 origin, direction;
    float length;
};
}
template <class A, class B>
struct BSTTuple {
    A first;
    B second;
    BSTTuple(const A& left, const B& right) : first(left), second(right) {}
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1>
    void ConstructItems(unsigned, unsigned, P0, P1);
};

template<> template<>
// src: PC_PDB_2019 0x1410bcbe0
void BSTArray<BSTTuple<CombatMathUtilities::LineSegment, float>, BSScrapArrayAllocator>::ConstructItems<CombatMathUtilities::LineSegment, float>(
    unsigned aiStartIndex, unsigned aiCount, CombatMathUtilities::LineSegment aP0, float aP1)
{
    BSTTuple<CombatMathUtilities::LineSegment, float>* next = static_cast<BSTTuple<CombatMathUtilities::LineSegment, float>*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSTTuple<CombatMathUtilities::LineSegment, float>(aP0, aP1);
}
}   // namespace f4m_1410bcbe0

// @f4 0x1410bcdd0
namespace f4m_1410bcdd0 {
class BSScrapArrayAllocator
{
public:
    unsigned __int64 m_owner;               // +0x00
    void* data;                             // +0x08
    unsigned int capacity;                  // +0x10
    unsigned int m_pad_0014;                // +0x14
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

struct BSFastNavmeshTriHandle
{
    void* m_pData;                          // +0x00
    unsigned short m_usIndex;               // +0x08
    unsigned char m_pad_000a[6];            // +0x0a
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdgeIndex;                         // +0x10
};

struct FindEdgePredicateB
{
    bool operator()(const BSFastNavmeshEdgeHandle& arEntry, const BSFastNavmeshEdgeHandle& arValue) const
    {
        return arEntry.m_pData == arValue.m_pData && arEntry.m_usIndex == arValue.m_usIndex;
    }
};

// src: reasoned name (pack has no decoration for 0x1410bce30)
template <class T, class Functor, class Allocator, class V>
unsigned int Find(const BSTArray<T, Allocator>& arArray, const V& arValue, unsigned int aiStartIndex, const Functor& arFunctor)
{
    unsigned int result = 0xFFFFFFFF;
    unsigned int i = aiStartIndex;
    while (i < arArray.size)
    {
        if (result != 0xFFFFFFFF)
            break;
        if (arFunctor(*(static_cast<const T*>(arArray.data) + i), arValue))
            result = i;
        i++;
    }
    return result;
}

template unsigned int Find<BSFastNavmeshEdgeHandle, FindEdgePredicateB, BSScrapArrayAllocator, BSFastNavmeshEdgeHandle>(
    const BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>&, const BSFastNavmeshEdgeHandle&, unsigned int, const FindEdgePredicateB&);
}   // namespace f4m_1410bcdd0

// @f4 0x1410bce30
namespace f4m_1410bce30 {
class BSScrapArrayAllocator
{
public:
    unsigned __int64 m_owner;               // +0x00
    void* data;                             // +0x08
    unsigned int capacity;                  // +0x10
    unsigned int m_pad_0014;                // +0x14
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

struct BSFastNavmeshTriHandle
{
    void* m_pData;                          // +0x00
    unsigned short m_usIndex;               // +0x08
    unsigned char m_pad_000a[6];            // +0x0a
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdgeIndex;                         // +0x10
};

struct FindEdgeFunctor
{
    bool operator()(const BSFastNavmeshEdgeHandle& arEntry, const BSFastNavmeshEdgeHandle& arValue) const
    {
        return arEntry.m_pData == arValue.m_pData && arEntry.m_usIndex == arValue.m_usIndex;
    }
};

// src: reasoned name (pack has no decoration for 0x1410bce30)
template <class T, class Functor, class Allocator, class V>
unsigned int Find(const BSTArray<T, Allocator>& arArray, const V& arValue, unsigned int aiStartIndex, const Functor& arFunctor)
{
    unsigned int result = 0xFFFFFFFF;
    unsigned int i = aiStartIndex;
    while (i < arArray.size)
    {
        if (result != 0xFFFFFFFF)
            break;
        if (arFunctor(*(static_cast<const T*>(arArray.data) + i), arValue))
            result = i;
        i++;
    }
    return result;
}

template unsigned int Find<BSFastNavmeshEdgeHandle, FindEdgeFunctor, BSScrapArrayAllocator, BSFastNavmeshEdgeHandle>(
    const BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>&, const BSFastNavmeshEdgeHandle&, unsigned int, const FindEdgeFunctor&);
}   // namespace f4m_1410bce30

// @f4 0x1410bce90
namespace f4m_1410bce90 {
// A scratched array allocator base.  src: PC_PDB_2019 type
struct BSScrapArrayAllocator {
    uint8_t m_pad000[8];
};

// src: PC_PDB_2019 (BSTArray<BSFastNavmeshEdgeHandle,BSScrapArrayAllocator>)
template <class T, class Alloc>
class BSTArray : public Alloc {
public:
    T* m_pData;                  // +0x08
    uint32_t m_uiField10;        // +0x10
    uint32_t m_uiField14;        // +0x14
    BSTArrayBase m_Base;         // +0x18

    unsigned int GetSize() const { return m_Base.size; }
    const T& operator[](unsigned int auiIndex) const { return m_pData[auiIndex]; }
};

// src: PC_PDB_2019 (BSFastNavmeshTriHandle)
struct BSFastNavmeshTriHandle {
    uint64_t m_uData0;   // +0x00
    uint16_t m_uData1;   // +0x08
    uint8_t m_pad00a[6];
};

// src: PC_PDB_2019 (BSFastNavmeshEdgeHandle)
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;      // +0x10
    uint8_t m_pad014[4];
};

// The comparator the template is instantiated with.  src: reasoned name
struct EdgeEqual {
    bool operator()(const BSFastNavmeshEdgeHandle& arLeft,
                    const BSFastNavmeshEdgeHandle& arRight) const
    {
        return arLeft.m_uData0 == arRight.m_uData0 && arLeft.m_uData1 == arRight.m_uData1;
    }
};

// Finds the first element at or after aiStartIndex that satisfies arFunctor,
// returning -1 when there is none.
unsigned int FUN_1410bce90(const BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>& arArray,
                           const BSFastNavmeshEdgeHandle& arValue,
                           unsigned int aiStartIndex,
                           const EdgeEqual& arFunctor)
{
    unsigned int result = (unsigned int)-1;

    for (unsigned int i = aiStartIndex;
         i < arArray.GetSize() && result == (unsigned int)-1; ++i)
    {
        if (arFunctor(arArray[i], arValue))
            result = i;
    }

    return result;
}
}   // namespace f4m_1410bce90

// @f4 0x1410bcef0
namespace f4m_1410bcef0 {
class Actor;
class TESForm;

class BGSObjectInstance {
public:
    TESForm* object;           // +0x00
    void* instanceData;        // +0x08
};

class CombatRange {
public:
    CombatRange() : minRange(0.0f), maxRange(0.0f) {}

    float minRange;            // +0x00
    float maxRange;            // +0x04
};

class CombatUtilities {
public:
    // Q14: noalias stands in for what the game's compiler saw of this function (it fills the range and keeps no
    // address), so the range's zero store is placed as in the game.
    __declspec(noalias) static void CalculateItemRanges(Actor* a_actor, const BGSObjectInstance& a_item, CombatRange& a_range,
                                    TESForm* a_ammo);
};

struct Form_1410bcef0 {
    uint8_t unk00[0x1a];
    uint8_t formType;          // +0x1a
    uint8_t unk1b[0x2cf - 0x1b];
    int8_t level;              // +0x2cf

    int32_t GetLevel() const { return level; }
};

struct Entry_1410bcef0 {
    BGSObjectInstance item;    // +0x00 (item.object is the form)
    uint8_t unk10[0x18];
};

template <class T>
class Iter_1410bcef0 {
public:
    explicit Iter_1410bcef0(T* a_ptr) : ptr(a_ptr) {}
    T& operator*() const { return *ptr; }
    T* operator->() const { return ptr; }
    Iter_1410bcef0& operator++()
    {
        ++ptr;
        return *this;
    }
    bool operator!=(const Iter_1410bcef0& a_other) const { return ptr != a_other.ptr; }

    T* ptr;
};

struct EntryArray_1410bcef0 {
    Iter_1410bcef0<Entry_1410bcef0> begin()
    {
        Entry_1410bcef0* first = 0;
        if (size) {
            first = data;
        }
        return Iter_1410bcef0<Entry_1410bcef0>(first);
    }
    Iter_1410bcef0<Entry_1410bcef0> end()
    {
        Entry_1410bcef0* last;
        if (!size) {
            last = 0;
        } else {
            last = data + size;
        }
        return Iter_1410bcef0<Entry_1410bcef0>(last);
    }

    Entry_1410bcef0* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;             // +0x10
};

struct Functor_1410bcef0 {
    void* unk00;
    Actor*** actor;            // +0x08
    float* best;               // +0x10
};

// The longest reach among the equipped weapons whose level is -1 to 6.
uint32_t FUN_1410bcef0(EntryArray_1410bcef0& a_array, const Functor_1410bcef0& a_functor)
{
    for (Entry_1410bcef0& entry : a_array) {
        Form_1410bcef0* form = reinterpret_cast<Form_1410bcef0*>(entry.item.object);
        if (form->formType == 0x2b) {
            switch (form->GetLevel()) {
            case -1:
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6: {
                Actor** const actor = *a_functor.actor;
                CombatRange range;
                CombatUtilities::CalculateItemRanges(*actor, entry.item, range, 0);
                float& best = *a_functor.best;
                best = best > range.maxRange ? best : range.maxRange;
                break;
            }
            default:
                break;
            }
        }
    }
    return 1;
}
}   // namespace f4m_1410bcef0

// @f4 0x1410bcfa0
namespace f4m_1410bcfa0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct EquippedItemObject
{
    uint8_t unk00[0x1A];
    uint8_t cFormType;
    uint8_t unk1B[0x2B4];
    int8_t cAnimType;
};

struct EquippedItem
{
    EquippedItemObject* pObject;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct OuterCapture
{
    bool* pbFound;
};

struct lambda_2f4071ce1e7aa93fe795c979d4586da5
{
    const uint8_t* pcFormType;
    OuterCapture* const* ppOuter;

    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        if (arItem.pObject->cFormType == *pcFormType)
        {
            OuterCapture* pOuter = *ppOuter;
            bool bMatch = false;
            int32_t iType = arItem.pObject->cAnimType;
            if (iType >= -1 && iType <= 6)
            {
                bMatch = true;
            }
            *pOuter->pbFound = bMatch;
            return *pOuter->pbFound ? BSContainer::kStop : BSContainer::kContinue;
        }
        return BSContainer::kContinue;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T* begin() const
    {
        return size == 0 ? 0 : static_cast<const T*>(data);
    }

    const T* end() const
    {
        return size == 0 ? 0 : static_cast<const T*>(data) + size;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor) const;
};

// src: PC_PDB_2019 0x1410bcfa0
template <>
template <>
BSContainer::ForEachResult BSTArray<EquippedItem, BSTArrayHeapAllocator>::ForEach<lambda_2f4071ce1e7aa93fe795c979d4586da5>(
    const lambda_2f4071ce1e7aa93fe795c979d4586da5& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    const EquippedItem* pIter = begin();
    const EquippedItem* pEnd = end();
    for (; pIter != pEnd; ++pIter)
    {
        eResult = functor(*pIter);
        if (eResult != BSContainer::kContinue)
        {
            break;
        }
    }
    return eResult;
}
}   // namespace f4m_1410bcfa0
