// src/f4staging/f4blk_141000000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14100c2f0
namespace f4m_14100c2f0 {
// addr: 0x14100c2f0
// src: reasoned from PC_PDB_2019 0x14100c2f0 names

struct NavmeshTri_14100c2f0 { char pad[0x10]; uint32_t flags; char pad14[4]; };
struct NavmeshInfo_14100c2f0 { char pad[0x28]; NavmeshTri_14100c2f0* triangles; };

struct CombatNavmeshSearchNode_14100c2f0 {
    NavmeshInfo_14100c2f0* pNavmesh;
    uint16_t usTriangle;
    char pad0a[6];
    float x, y, z;
    float fDistance;
};

struct CombatCoverSearch_14100c2f0 {
    char pad00[0x20];
    float fMinDistance;
    float fMaxDistanceOffset;
    char pad28[0x4c - 0x28];
    float x, y, z;
};

struct Vec3_14100c2f0 {
    float x, y, z;
    float SqrLength() const { return x * x + y * y + z * z; }
    Vec3_14100c2f0 operator-(const Vec3_14100c2f0& o) const { Vec3_14100c2f0 r = { x - o.x, y - o.y, z - o.z }; return r; }
};

extern const unsigned DAT_1437b50dc; // cover mask
extern const float DAT_143720318;

class CombatCoverUtilities_14100c2f0 {
public:
    static bool FUN_14100c2f0(const CombatNavmeshSearchNode_14100c2f0& arNode, CombatCoverSearch_14100c2f0* apCoverSearch);
};

// CombatCoverUtilities::CheckCover
bool CombatCoverUtilities_14100c2f0::FUN_14100c2f0(const CombatNavmeshSearchNode_14100c2f0& arNode, CombatCoverSearch_14100c2f0* apCoverSearch)
{
    if ((DAT_1437b50dc & arNode.pNavmesh->triangles[arNode.usTriangle].flags) > 0) {
        Vec3_14100c2f0 d = *(const Vec3_14100c2f0*)&arNode.x - *(const Vec3_14100c2f0*)&apCoverSearch->x;
        float distSq = d.SqrLength();
        float minDist = apCoverSearch->fMinDistance;
        float maxDist = DAT_143720318 + apCoverSearch->fMaxDistanceOffset;
        if (distSq >= minDist * minDist && distSq <= maxDist * maxDist)
            return true;
    }
    return false;
}
}   // namespace f4m_14100c2f0
