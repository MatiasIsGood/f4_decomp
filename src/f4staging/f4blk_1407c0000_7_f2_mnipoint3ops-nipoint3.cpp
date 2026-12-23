// src/f4staging/f4blk_1407c0000_7_f2_mnipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x1407c7210
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1407c7210 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

// src: PC_PDB_2019 (BGSTerrainManager: the lowest LOD at 0x20, the forced LOD at 0xa8/0xac; layout from its use)
class BGSTerrainManager
{
public:
    char cData00[0x20];
    unsigned int uiMinLOD;        // 0x20
    char cData24[0xa8 - 0x24];
    bool bForceLOD;               // 0xa8
    unsigned int uiForcedLOD;     // 0xac
};

extern float DAT_145a54574;   // the size of one cell
extern float DAT_145a54564;   // the split distance multiplier

// src: PC_PDB_2019 (BGSTerrainNode: pManager at 0x00, uiNodeState at 0x40, the base cell at 0x48)
class BGSTerrainNode
{
public:
    bool ShouldSplitTerrain(const NiPoint3& aViewPosition);
    // The node's size in cells, from its state.
    unsigned int GetSize() const { return (uiNodeState >> 21) & 0x3fc; }
    // Whether the node is marked to split regardless of distance.
    bool GetAlwaysSplit() const { return (uiNodeState >> 14) & 1; }

private:
    float GetRangeSq(const NiPoint3& aViewPosition);

public:
    BGSTerrainManager* pManager;     // 0x00
    char cData08[0x40 - 0x08];
    unsigned int uiNodeState;        // 0x40
    unsigned int uiNodeNumber;       // 0x44
    short sBaseCellX;                // 0x48
    short sBaseCellY;                // 0x4a
};

// src: PC_PDB_2019 0x1407c7210
bool BGSTerrainNode::ShouldSplitTerrain(const NiPoint3& aViewPosition)
{
    const unsigned int uiSize = GetSize();
    if (uiSize == pManager->uiMinLOD)
        return false;
    if (pManager->bForceLOD)
    {
        if (uiSize != pManager->uiForcedLOD)
            return true;
        return false;
    }
    if (GetAlwaysSplit())
        return true;
    const float fCellSize = DAT_145a54574;
    const NiPoint3 kMin(sBaseCellX * fCellSize, sBaseCellY * fCellSize, 0.0f);
    const float fHalfSize = uiSize * fCellSize * 0.5f;
    const NiPoint3 kCenter = kMin + NiPoint3(fHalfSize, fHalfSize, 0.0f);
    const NiPoint3 kDiff = kCenter - kMin;
    const float fSplitDistance = sqrtf(kDiff.x * kDiff.x + kDiff.y * kDiff.y + kDiff.z * kDiff.z) * DAT_145a54564;
    return GetRangeSq(aViewPosition) < fSplitDistance * fSplitDistance;
}
}   // namespace f4m_1407c7210
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
