// src/f4staging/f4blk_142550000_9_f2_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x142559400
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_142559400 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

struct BSNavmeshTriangle {
    unsigned short vertices[3];
    unsigned short triangles[3];
    float height;
    unsigned int triangleFlags;
    char traversalFlags;
};

class BSNavmesh {
public:
    char pad0[0x10];
    NiPoint3* vertices;
    char pad1[0x10];
    BSNavmeshTriangle* triangles;
};

struct BSFastNavmeshEdgeHandle {
    BSNavmesh* navmesh;
    unsigned short triangle;
    __declspec(align(8)) int edge;
    BSFastNavmeshEdgeHandle() {}
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& o) : navmesh(o.navmesh), triangle(o.triangle), edge(o.edge) {}
    BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& o) { navmesh = o.navmesh; triangle = o.triangle; edge = o.edge; return *this; }
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 location;
    BSFastNavmeshEdgeLocation() {}
    BSFastNavmeshEdgeLocation(const BSFastNavmeshEdgeLocation& o) : BSFastNavmeshEdgeHandle(o), location(o.location) {}
    BSFastNavmeshEdgeLocation& operator=(const BSFastNavmeshEdgeLocation& o) { BSFastNavmeshEdgeHandle::operator=(o); location = o.location; return *this; }
};

struct BSNavmeshRaycast {
    const BSFastNavmeshEdgeLocation& rStartLocation;
    const NiPoint3& rGoalLocation;

    template <class FindMatchingEdgeFunctor, class TraverseFunctor>
    bool Cast(FindMatchingEdgeFunctor& arFindMatchingEdgeFunctor, TraverseFunctor& arTraverseFunctor, BSFastNavmeshEdgeLocation& arOutLocation);
};

class FindMatchingEdgeFunctorUseHandles {
};

class PathSmootherAddNodeForWaterPath {
public:
    char nodes[0x40];
    const NiPoint3* pointOnPlane;
    const NiPoint3* planeNormal;
};

extern int FUN_1424b46f0(BSNavmesh *self, unsigned short aTriIndex, class NiPoint3 const & arRayStart, class NiPoint3 const & arRayEnd, class NiPoint3 & arOUTIntersectionPoint);
extern int FUN_1424af6b0(struct BSFastNavmeshEdgeHandle const & arEdge);
extern bool FUN_1424af450(struct BSFastNavmeshEdgeHandle const & arThisEdge, struct BSFastNavmeshEdgeHandle & arRetOtherEdge);
extern bool FUN_1424c9620(class NiPoint3 const & arPoint, class NiPoint3 const & arPointOnPlane, class NiPoint3 const & arPlaneNormal, float & arfOutPlaneZ);
extern bool FUN_1424b3360(BSNavmesh const *self, unsigned short ausTriangleIndex, class NiPoint3 const & arLocation, float & arfRetZCoord);
extern unsigned int FUN_14255a9a0(void *self, struct BSFastNavmeshEdgeLocation const & aValue);
extern bool FUN_1424aedf0(BSNavmesh *self, unsigned short ausTriIndex, int aiEdgeIndex, class NiPoint3 * apRetVert1, class NiPoint3 * apRetVert2);
extern bool FUN_1424c75f0(class NiPoint3 const & arSegment1, class NiPoint3 const & arSegment2, class NiPoint3 const & arLine1, class NiPoint3 const & arLine2, float & arfReturnParameter);

extern float DAT_14302e784;

// src: PC_PDB_2019 0x142559400
template <class FindMatchingEdgeFunctor, class TraverseFunctor>
bool BSNavmeshRaycast::Cast(FindMatchingEdgeFunctor& arFindMatchingEdgeFunctor, TraverseFunctor& arTraverseFunctor, BSFastNavmeshEdgeLocation& arOutLocation)
{
    bool result = rStartLocation.navmesh != 0;
    if (result) {
        NiPoint3 rayStart = rStartLocation.location;
        NiPoint3 rayEnd = rGoalLocation;
        BSFastNavmeshEdgeLocation hcurrentEdge = rStartLocation;
        BSFastNavmeshEdgeHandle hmatchingEdge;
        NiPoint3 edgeVert0;
        NiPoint3 edgeVert1;
        float fsegmentParameter;
        float ftriZ;
        unsigned int count = 0;
        do {
            hcurrentEdge.edge = FUN_1424b46f0(hcurrentEdge.navmesh, hcurrentEdge.triangle, rayStart, rayEnd, hcurrentEdge.location);
            if (hcurrentEdge.edge == -1)
                break;
            result = ++count < 1000;
            if (!result)
                break;
            int type = FUN_1424af6b0(hcurrentEdge);
            if (!FUN_1424af450(hcurrentEdge, hmatchingEdge)) {
                result = false;
                break;
            }
            BSFastNavmeshEdgeLocation loc = hcurrentEdge;
            float planeZ = hcurrentEdge.location.z;
            ftriZ = hcurrentEdge.location.z;
            if (FUN_1424c9620(loc.location, *arTraverseFunctor.pointOnPlane, *arTraverseFunctor.planeNormal, planeZ)
                && FUN_1424b3360(hcurrentEdge.navmesh, hcurrentEdge.triangle, hcurrentEdge.location, ftriZ)
                && planeZ < ftriZ)
                FUN_14255a9a0(&arTraverseFunctor, loc);
            result = true;
            if (type != -1) {
                result = FUN_1424aedf0(hmatchingEdge.navmesh, hmatchingEdge.triangle, hmatchingEdge.edge, &edgeVert1, &edgeVert0);
                if (!result)
                    break;
                fsegmentParameter = 0.5f;
                FUN_1424c75f0(edgeVert1, edgeVert0, rayStart, rayEnd, fsegmentParameter);
                if (fsegmentParameter > 1.0f)
                    fsegmentParameter = 1.0f;
                else if (fsegmentParameter < 0.0f)
                    fsegmentParameter = 0.0f;
                NiPoint3 d = edgeVert0 - edgeVert1;
                rayStart = edgeVert1 + d * fsegmentParameter;
                const BSNavmeshTriangle& tri = hmatchingEdge.navmesh->triangles[hmatchingEdge.triangle];
                const NiPoint3* verts = hmatchingEdge.navmesh->vertices;
                NiPoint3 c = verts[tri.vertices[0]]; c += verts[tri.vertices[1]]; c += verts[tri.vertices[2]]; c *= 0.333333f;
                rayStart = (c - rayStart) * DAT_14302e784 + rayStart;
                NiPoint3 r = rayEnd - rayStart; float cross = r.y * d.x - r.x * d.y;
                if (!(cross > 0.0f))
                    rayEnd = rayStart;
            }
            hcurrentEdge.navmesh = hmatchingEdge.navmesh;
            hcurrentEdge.triangle = hmatchingEdge.triangle;
            hcurrentEdge.edge = hmatchingEdge.edge;
        } while (hcurrentEdge.edge != -1);
        arOutLocation = hcurrentEdge;

        if (result) {
            arOutLocation.edge = -1;
            fsegmentParameter = rayEnd.z;
            FUN_1424b3360(arOutLocation.navmesh, arOutLocation.triangle, rayEnd, fsegmentParameter);
            arOutLocation.location.x = rayEnd.x;
            arOutLocation.location.y = rayEnd.y;
            arOutLocation.location.z = fsegmentParameter;
        }
    }
    return result;
}

template bool BSNavmeshRaycast::Cast<FindMatchingEdgeFunctorUseHandles, PathSmootherAddNodeForWaterPath>(FindMatchingEdgeFunctorUseHandles&, PathSmootherAddNodeForWaterPath&, BSFastNavmeshEdgeLocation&);
}   // namespace f4m_142559400
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
