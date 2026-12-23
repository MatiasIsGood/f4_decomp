// src/f4staging/f4blk_142510000_a_f2_mnipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x14251a470
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_14251a470 {
#define NIPOINT3OPS_SPECIAL_MEMBERS

struct BSNavmeshData {
    uint64_t unk00;
    uint64_t unk08;
    NiPoint3* pVertices;
};

struct NavmeshSearchTraversalData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    BSNavmeshData* pNavmesh;
    uint64_t unk20;
    uint32_t uiEdge;
    uint32_t unk2c;
    uint64_t unk30;
    uint64_t unk38;
    const uint16_t* pTriangle;
};

class NiPoint2 {
public:
    float x;
    float y;
};

class NavmeshSearchEdgeLengthFilter {
public:
    bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost);
    float fMaxEdgeLength;
};

// src: PC_PDB_2019 0x14251a470
bool NavmeshSearchEdgeLengthFilter::CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost)
{
    const NiPoint3* pVerts = arTraversalData.pNavmesh->pVertices;
    const NiPoint3& a = pVerts[arTraversalData.pTriangle[arTraversalData.uiEdge]];
    NiPoint2 kA = { a.x, a.y };
    const NiPoint3& b = pVerts[arTraversalData.pTriangle[(uint32_t)((int)(arTraversalData.uiEdge + 1) % 3)]];
    float dx = kA.x - b.x;
    float dy = kA.y - b.y;
    float fLength = sqrtf(dy * dy + dx * dx);
    float t = 1.0f - fLength / fMaxEdgeLength;
    if (t > 1.0f)
        t = 1.0f;
    else if (t < 0.0f)
        t = 0.0f;
    arfInOutCost = (t + 1.0f) * 0.5f * arfInOutCost;
    return true;
}
}   // namespace f4m_14251a470
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
