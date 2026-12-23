// src/f4staging/f4blk_140780000_1_f2_mnipoint3copy-nipoint3math-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x140781020
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_140781020 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

// src: PC_PDB_2019 (BSFastNavmeshTriLocation: the navmesh, the triangle and the point on it)
struct BSFastNavmeshTriLocation
{
    void* pNavmesh;            // 0x00
    unsigned short usTriangle; // 0x08
    char cData0A[6];
    NiPoint3 kLocation;        // 0x10
};

// src: PC_PDB_2019 (BSFastNavmeshEdgeHandle)
struct BSFastNavmeshEdgeHandle
{
};

// src: PC_PDB_2019 (BSNavmeshTriangle: the flags byte at 0x14; bit 1 is reasoned as the "preferred" mark)
struct BSNavmeshTriangle
{
    char cData00[0x14];
    unsigned char ucFlags;     // 0x14
};

// src: PC_PDB_2019 (AStarNode<Location, Edge>: the node's score at 0x04 and its location at 0x08)
template <class Location, class Edge>
class AStarNode
{
public:
    unsigned int uiIndex;      // 0x00
    float fCost;               // 0x04
    Location kLocation;        // 0x08
};

// The path search settings this search reads (the two flags are reasoned).
struct NavMeshSearchSettings
{
    char cData000[0x180];
    bool bPreferMarked;        // 0x180
    bool bPreferUnmarked;      // 0x181
};

// The score scale for a preferred triangle (in writable data; its name is not in the symbol map).
extern float DAT_1438a6a40;

// src: PC_PDB_2019 (NavMeshSearchClosePoint: the target point at 0x1AC and the search radius at 0x1B8)
class NavMeshSearchClosePoint
{
public:
    void SetNodeData(AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>* apNode, const BSFastNavmeshTriLocation& arLocation, const BSNavmeshTriangle* apTriangle) const;

    char cData000[0x168];
    NavMeshSearchSettings* pSettings;   // 0x168
    char cData170[0x3C];
    NiPoint3 kTarget;                   // 0x1AC
    float fRadius;                      // 0x1B8
};

// The node's score: how far inside the search radius its point lies, scaled down on a preferred triangle and kept
// between 0 and the radius.
// src: PC_PDB_2019 0x140781020
void NavMeshSearchClosePoint::SetNodeData(AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>* apNode, const BSFastNavmeshTriLocation& arLocation, const BSNavmeshTriangle* apTriangle) const
{
    apNode->kLocation.pNavmesh = arLocation.pNavmesh;
    apNode->kLocation.usTriangle = arLocation.usTriangle;
    apNode->kLocation.kLocation = arLocation.kLocation;
    const bool bMarked = ((apTriangle->ucFlags >> 1) & 1) != 0;
    const bool bPreferHere = pSettings->bPreferMarked && bMarked;
    const bool bPreferOther = pSettings->bPreferUnmarked && !bMarked;
    const float fScale = (bPreferHere || bPreferOther) ? DAT_1438a6a40 : 1.0f;
    NiPoint3 kOffset = arLocation.kLocation;
    kOffset -= kTarget;
    const float fDistance = kOffset.Length();
    const float fCost = (fRadius - fDistance) * fScale;
    apNode->fCost = fCost > fRadius ? fRadius : (fCost < 0.0f ? 0.0f : fCost);
}
}   // namespace f4m_140781020
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
