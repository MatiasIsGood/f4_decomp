// src/f4staging/f4blk_142520000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x14252d4e0
namespace f4m_14252d4e0 {
// One navmesh triangle (24 bytes); only what this function needs.
struct BSNavmeshTriangle {
    unsigned short ausVertices[3];        // 0x00
    unsigned short ausEdges[3];           // 0x06
    float fCoverValue;                    // 0x0c
    unsigned int uiCoverFlags;            // 0x10
    unsigned char ucFlags;                // 0x14 (bit 1: preferred, reasoned)
};

// src: PC_PDB_2019 (class key); only what this function needs
class BSNavmesh {
public:
    char acUnknown[0x28];
    BSNavmeshTriangle* pTriangles;        // 0x28 (BSTArray data)
};

// src: PC_PDB_2019 (layout)
struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavmesh;                  // 0x00
    unsigned short usTriangle;            // 0x08
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle {
    int iEdgeIndex;                       // 0x10
};

struct BSFastNavmeshEdgeLocation : public BSFastNavmeshEdgeHandle {
    NiPoint3 Location;                    // 0x18
};

enum EDGE_EXTRA_INFO_TYPE { EDGE_EXTRA_INFO_NONE = -1 };

// src: PC_PDB_2019 (class key)
struct EdgeFilterFunctor {
    bool operator()(const BSFastNavmeshEdgeLocation& arSource, const BSFastNavmeshEdgeHandle& arDest, EDGE_EXTRA_INFO_TYPE aEdgeType);   // 0x14252d6b0
};

namespace {

// Whether a triangle is flagged preferred.  src: PC_PDB_2019 (name)
struct FlaggedPreferredTrianglesArePreferredFunctor {
    bool operator()(const BSNavmeshTriangle& arTriangle) const { return (arTriangle.ucFlags >> 1) & 1; }
};

// Counts how much of a smoothed path runs over preferred triangles.  src: PC_PDB_2019 (name); field names reasoned
template <class PREFERRED, class FILTER>
class PathSmootherCountPreferredPercentFunctor {
public:
    bool operator()(const BSFastNavmeshEdgeLocation& arSource, const BSFastNavmeshEdgeHandle& arDest, EDGE_EXTRA_INFO_TYPE aEdgeType);

    FILTER* pFilter;                      // 0x00
    void* pUnknown08;                     // 0x08
    NiPoint3 kLastLocation;               // 0x10
    float fPreferredLength;               // 0x1c
    float fPreferredWeight;               // 0x20
    bool bLastPreferred;                  // 0x24
};

// src: PC_PDB_2019 0x14252d4e0
template <>
bool PathSmootherCountPreferredPercentFunctor<FlaggedPreferredTrianglesArePreferredFunctor, EdgeFilterFunctor>::operator()(
    const BSFastNavmeshEdgeLocation& arSource, const BSFastNavmeshEdgeHandle& arDest, EDGE_EXTRA_INFO_TYPE aEdgeType)
{
    bool bResult = (*pFilter)(arSource, arDest, aEdgeType);
    const BSNavmeshTriangle* pTriangle = &arDest.pNavmesh->pTriangles[arDest.usTriangle];
    if (bResult && pTriangle) {
        bool bPreferred = FlaggedPreferredTrianglesArePreferredFunctor()(*pTriangle);
        if (bPreferred != bLastPreferred) {
            float fDX = arSource.Location.x - kLastLocation.x;
            float fDY = arSource.Location.y - kLastLocation.y;
            float fDZ = arSource.Location.z - kLastLocation.z;
            float fDistance = sqrtf(fDX * fDX + fDY * fDY + fDZ * fDZ);
            NiPoint3& rLast = kLastLocation;   // Q14: written through a reference, as the game's reload of bLastPreferred shows
            rLast.x = arSource.Location.x;
            rLast.y = arSource.Location.y;
            rLast.z = arSource.Location.z;
            fPreferredLength += (bLastPreferred ? fPreferredWeight : 1.0f) * fDistance;
            bLastPreferred = bPreferred;
        }
    }
    return bResult;
}

} // namespace
}   // namespace f4m_14252d4e0

// @f4 0x14252d5c0
namespace f4m_14252d5c0 {
// One navmesh triangle (24 bytes); only what this function needs.
struct BSNavmeshTriangle {
    unsigned short ausVertices[3];        // 0x00
    unsigned short ausEdges[3];           // 0x06
    float fCoverValue;                    // 0x0c
    unsigned int uiCoverFlags;            // 0x10
    unsigned char ucFlags;                // 0x14 (bit 1: preferred, reasoned)
};

// src: PC_PDB_2019 (class key); only what this function needs
class BSNavmesh {
public:
    char acUnknown[0x28];
    BSNavmeshTriangle* pTriangles;        // 0x28 (BSTArray data)
};

// src: PC_PDB_2019 (layout)
struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavmesh;                  // 0x00
    unsigned short usTriangle;            // 0x08
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle {
    int iEdgeIndex;                       // 0x10
};

struct BSFastNavmeshEdgeLocation : public BSFastNavmeshEdgeHandle {
    NiPoint3 Location;                    // 0x18
};

enum EDGE_EXTRA_INFO_TYPE { EDGE_EXTRA_INFO_NONE = -1 };

// src: PC_PDB_2019 (class key)
struct EdgeFilterFunctor {
    bool operator()(const BSFastNavmeshEdgeLocation& arSource, const BSFastNavmeshEdgeHandle& arDest, EDGE_EXTRA_INFO_TYPE aEdgeType);   // 0x14252d6b0
};

namespace {

// Whether a triangle lies on the given path.  src: PC_PDB_2019 (name)
class PathTriangleArePreferredFunctor {
public:
    bool IsPreferred(const BSFastNavmeshTriHandle& arHandle, const BSNavmeshTriangle& arTriangle);
};

// Counts how much of a smoothed path runs over preferred triangles.  src: PC_PDB_2019 (name); field names reasoned
template <class PREFERRED, class FILTER>
class PathSmootherCountPreferredPercentFunctor {
public:
    bool operator()(const BSFastNavmeshEdgeLocation& arSource, const BSFastNavmeshEdgeHandle& arDest, EDGE_EXTRA_INFO_TYPE aEdgeType);

    FILTER* pFilter;                      // 0x00
    PREFERRED* pPreferred;                // 0x08
    NiPoint3 kLastLocation;               // 0x10
    float fPreferredLength;               // 0x1c
    float fPreferredWeight;               // 0x20
    bool bLastPreferred;                  // 0x24
};

// src: PC_PDB_2019 0x14252d5c0
template <>
bool PathSmootherCountPreferredPercentFunctor<PathTriangleArePreferredFunctor, EdgeFilterFunctor>::operator()(
    const BSFastNavmeshEdgeLocation& arSource, const BSFastNavmeshEdgeHandle& arDest, EDGE_EXTRA_INFO_TYPE aEdgeType)
{
    bool bResult = (*pFilter)(arSource, arDest, aEdgeType);
    const BSNavmeshTriangle* pTriangle = &arDest.pNavmesh->pTriangles[arDest.usTriangle];
    if (bResult && pTriangle) {
        bool bPreferred = pPreferred->IsPreferred(arDest, *pTriangle);
        if (bPreferred != bLastPreferred) {
            float fDX = arSource.Location.x - kLastLocation.x;
            float fDY = arSource.Location.y - kLastLocation.y;
            float fDZ = arSource.Location.z - kLastLocation.z;
            float fDistance = sqrtf(fDX * fDX + fDY * fDY + fDZ * fDZ);
            NiPoint3& rLast = kLastLocation;   // Q14: written through a reference, as the game's reload of bLastPreferred shows
            rLast.x = arSource.Location.x;
            rLast.y = arSource.Location.y;
            rLast.z = arSource.Location.z;
            fPreferredLength += (bLastPreferred ? fPreferredWeight : 1.0f) * fDistance;
            bLastPreferred = bPreferred;
        }
    }
    return bResult;
}

} // namespace
}   // namespace f4m_14252d5c0
