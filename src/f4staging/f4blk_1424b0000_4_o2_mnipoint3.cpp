// src/f4staging/f4blk_1424b0000_4_o2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"

// @f4 0x1424b4e90
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1424b4e90 {
#define NIPOINT3_SPECIAL_MEMBERS

enum ANGLE_DIRECTION {
    ANGLE_DIRECTION_CW = 0,
    ANGLE_DIRECTION_CCW = 1
};

static inline float AbsFloat(float afVal) {
    return afVal < 0.0f ? -afVal : afVal;
}

struct AngleSinCos {
    float fCos;
    float fSin;
};

struct Sphere {
    NiPoint3 Center;
    float fRadius;
};

struct Segment {
    Segment(const NiPoint3& aStart, const NiPoint3& aEnd)
        : Start(aStart.x, aStart.y, aStart.z)
        , End(aEnd.x, aEnd.y, aEnd.z)
    {}

    NiPoint3 Start;
    NiPoint3 End;
};

namespace BSNavMeshInternal {
    enum FIND_SPHERE_INTERSECTING_EDGE {
        FSIE_NONE = 0,
        FSIE_FOUND = 1
    };

    struct FSIEResult {
        FIND_SPHERE_INTERSECTING_EDGE eType;
        int iEdge;
        AngleSinCos Angle;
    };
}

namespace BSRandom {
    float Float(float afMin, float afMax);
}

struct BSNavmeshMath {
    struct CSIResult {
        int eEndpointType;
        AngleSinCos Angle;
        float fT;
    };

    struct CSIResults {
        int eResult;
        CSIResult Results[2];
    };

    static bool CircleSegmentIntersection(const Sphere& aSphere, const Segment& aSegment, CSIResults& arResults);
};

struct BSNavmeshVertex {
    NiPoint3 Location;
};

struct BSNavmeshTriangle {
    uint16_t ausVertices[3];
    uint16_t ausNeighbors[3];
    uint32_t uiFlags;
    uint16_t usCoverFlags;
    uint16_t usGridCell;
    uint32_t uiExtraInfo;
};

struct BSIntrusiveRefCounted {
    int32_t iRefCount;
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();

    void FindNextSphereIntersectingEdge(
        BSNavMeshInternal::FSIEResult& arResult,
        unsigned short ausTri,
        int aiIgnoreEdge,
        AngleSinCos const& aIgnoreAngle,
        ANGLE_DIRECTION aDirection,
        Sphere& aCircle);

    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
};

// src: PC_PDB_2019 0x1424b4e90
void BSNavmesh::FindNextSphereIntersectingEdge(
    BSNavMeshInternal::FSIEResult& arResult,
    unsigned short ausTri,
    int aiIgnoreEdge,
    AngleSinCos const& aIgnoreAngle,
    ANGLE_DIRECTION aDirection,
    Sphere& aCircle)
{
    arResult.eType = BSNavMeshInternal::FSIE_NONE;

    const BSNavmeshVertex* pVertices = static_cast<const BSNavmeshVertex*>(Vertices.data);

    NiPoint3 edgeVerts[3];
    for (int v = 0; v < 3; ++v) {
        edgeVerts[v].x = pVertices[static_cast<const BSNavmeshTriangle*>(Triangles.data)[ausTri].ausVertices[v]].Location.x;
        edgeVerts[v].y = pVertices[static_cast<const BSNavmeshTriangle*>(Triangles.data)[ausTri].ausVertices[v]].Location.y;
        edgeVerts[v].z = pVertices[static_cast<const BSNavmeshTriangle*>(Triangles.data)[ausTri].ausVertices[v]].Location.z;
    }

    int iStep = (aDirection != ANGLE_DIRECTION_CW) ? 2 : 1;
    int iEdge = aiIgnoreEdge;

    for (int i = 0; i < 4; ++i) {
        Segment edge(edgeVerts[iEdge], edgeVerts[(iEdge + 1) % 3]);

        BSNavmeshMath::CSIResults results;
        BSNavmeshMath::CircleSegmentIntersection(aCircle, edge, results);

        switch (results.eResult) {
        case 1:
        case 2:
            if (i != 0) {
                arResult.Angle.fCos = results.Results[0].Angle.fCos;
                arResult.Angle.fSin = results.Results[0].Angle.fSin;
                arResult.iEdge = iEdge;
                arResult.eType = BSNavMeshInternal::FSIE_FOUND;
            }
            break;

        case 3:
            aCircle.fRadius += BSRandom::Float(-0.1f, 0.1f);
            --i;
            iEdge -= iStep;
            break;

        case 4: {
            int iIndex = 0;
            if (i == 0) {
                if (aDirection == ANGLE_DIRECTION_CW) {
                    iIndex = (results.Results[0].fT > results.Results[1].fT) ? 0 : 1;
                } else {
                    iIndex = (results.Results[1].fT > results.Results[0].fT) ? 0 : 1;
                }
                static const float fTol = 0.01f;
                if (AbsFloat(results.Results[iIndex].Angle.fCos - aIgnoreAngle.fCos) > fTol ||
                    AbsFloat(results.Results[iIndex].Angle.fSin - aIgnoreAngle.fSin) > fTol) {
                    arResult.Angle.fCos = results.Results[iIndex].Angle.fCos;
                    arResult.Angle.fSin = results.Results[iIndex].Angle.fSin;
                    arResult.iEdge = iEdge;
                    arResult.eType = BSNavMeshInternal::FSIE_FOUND;
                }
            } else {
                if (aDirection == ANGLE_DIRECTION_CW) {
                    iIndex = (results.Results[1].fT > results.Results[0].fT) ? 0 : 1;
                } else {
                    iIndex = (results.Results[0].fT > results.Results[1].fT) ? 0 : 1;
                }
                arResult.Angle.fCos = results.Results[iIndex].Angle.fCos;
                arResult.Angle.fSin = results.Results[iIndex].Angle.fSin;
                arResult.iEdge = iEdge;
                arResult.eType = BSNavMeshInternal::FSIE_FOUND;
            }
            break;
        }
        }

        int iNext = iEdge + iStep;
        iEdge = iNext % 3;
    }
}
}   // namespace f4m_1424b4e90
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
