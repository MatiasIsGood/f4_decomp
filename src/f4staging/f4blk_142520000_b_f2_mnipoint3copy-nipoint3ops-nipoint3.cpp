// src/f4staging/f4blk_142520000_b_f2_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <math.h>

// @f4 0x14252b5f0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14252b5f0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// One navmesh triangle: its three vertex indices and the triangles across its three edges.
struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t neighbours[3];
    float height;
    uint32_t edgeFlags;
    uint8_t unknownFlag : 1;
    uint8_t preferred : 1;
    uint8_t otherFlags : 6;
    uint8_t extraFlags;
    uint16_t coverFlags;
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

    BSNavmeshTriangle* GetTriangle(uint16_t index) { return &static_cast<BSNavmeshTriangle*>(triangles.data)[index]; }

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
class FindMatchingEdgeFunctorUseHandles {
public:
    bool operator()(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge)
    {
        return BSNavmesh::FUN_1424af450(edge, matchingEdge);
    }
};

// Decides edge by edge whether a path may cross.  src: modding community (Buffout 4 PDB)
class EdgeFilterFunctor {
public:
    bool operator()(BSFastNavmeshEdgeLocation& from, BSFastNavmeshEdgeHandle& to, EDGE_EXTRA_INFO_TYPE edgeType)
    {
        return FUN_14252d6b0(from, to, edgeType);
    }

    // EdgeFilterFunctor::operator()  // src: modding community (Buffout 4 PDB)
    bool FUN_14252d6b0(BSFastNavmeshEdgeLocation& from, BSFastNavmeshEdgeHandle& to, EDGE_EXTRA_INFO_TYPE edgeType);
};

namespace {
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 location;
    uint32_t pad1c;
};

struct PathTriangleMap {
    // BSTScatterTable<const BSNavmeshTriangle*, uint32_t>::GetAtImpl
    bool FUN_14252da60(const BSNavmeshTriangle* const& arKey, uint32_t& arValue) const;
};

struct PathTriangleMapOwner {
    uint64_t unk00;
    PathTriangleMap kMap;
};

struct PathTriangleList {
    uint64_t unk00;
    BSNavmeshTriangleArray kTriangles;
};

// A triangle is preferred when it lies on the current path: the next path triangle, or any triangle of the path map.
class PathTriangleArePreferredFunctor {
public:
    static bool IsSameTriangle(const BSFastNavmeshTriHandle& arA, const BSFastNavmeshTriHandle& arB)
    {
        return arA.navmesh == arB.navmesh && arA.triangle == arB.triangle;
    }
    bool IsPreferred(const BSFastNavmeshTriHandle& arHandle, const BSNavmeshTriangle& arTriangle)
    {
        const BSNavmeshTriangle* pTriangle = &arTriangle;
        if (uiIndex != (uint32_t)-1) {
            bool bResult;
            uint32_t uiNew;
            if (uiIndex < pPath->kTriangles.size - 1) {
                uiNew = uiIndex + 1;
                if (IsSameTriangle(arHandle, static_cast<BSFastNavmeshTriLocation*>(pPath->kTriangles.data)[uiNew])) {
                    bResult = true;
                } else {
                    bResult = false;
                    uiNew = (uint32_t)-1;
                }
            } else {
                bResult = false;
                uiNew = (uint32_t)-1;
            }
            uiIndex = uiNew;
            return bResult;
        }
        return pOwner->kMap.FUN_14252da60(pTriangle, uiIndex);
    }

    PathTriangleMapOwner* pOwner;
    PathTriangleList* pPath;
    uint32_t uiIndex;
};

// Passes each edge to an edge filter and, along the way, sums the length walked, with the stretches through preferred
// triangles weighted.  src: modding community (Buffout 4 PDB)
template <class IsPreferredFunctor, class EdgeFilter>
class PathSmootherCountPreferredPercentFunctor {
public:
    bool operator()(BSFastNavmeshEdgeLocation& from, BSFastNavmeshEdgeHandle& to, EDGE_EXTRA_INFO_TYPE edgeType)
    {
        bool canCross = edgeFilter(from, to, edgeType);
        BSNavmeshTriangle* triangle = to.navmesh->GetTriangle(to.triangle);
        if (canCross && triangle) {
            bool preferred = isPreferred.IsPreferred(to, *triangle);
            if (preferred != lastPreferred) {
                NiPoint3 offset = from.location - lastLocation;
                float distance = sqrtf(offset.x * offset.x + offset.y * offset.y + offset.z * offset.z);
                lastLocation = from.location;
                float weight = lastPreferred ? preferredWeight : 1.0f;
                lastPreferred = preferred;
                weightedLength += weight * distance;
            }
        }
        return canCross;
    }

    EdgeFilter& edgeFilter;
    IsPreferredFunctor& isPreferred;
    NiPoint3 lastLocation;
    float weightedLength;
    float preferredWeight;
    bool lastPreferred;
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
// src: PC_PDB_2019 0x14252b5f0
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

template bool BSNavmeshRaycast::Cast<FindMatchingEdgeFunctorUseHandles, PathSmootherCountPreferredPercentFunctor<PathTriangleArePreferredFunctor, EdgeFilterFunctor>>(
    FindMatchingEdgeFunctorUseHandles& matchEdge, PathSmootherCountPreferredPercentFunctor<PathTriangleArePreferredFunctor, EdgeFilterFunctor>& canTraverse, BSFastNavmeshEdgeLocation& result);
}   // namespace f4m_14252b5f0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
