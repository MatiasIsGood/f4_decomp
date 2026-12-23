// src/f4staging/f4blk_140690000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140696160
namespace f4m_140696160 {
// BSTreeManager::SetWindMagnitude  // src: PDB 1.10.155

struct BSTreeManager {
    char _pad0[0x78];
    float fWindStrength;    // src: PDB 1.10.155
    float fLastUpdateTime;  // src: PDB 1.10.155
    float fLodDistSqr;      // src: PDB 1.10.155
};

struct ShadowSceneNode {
    char _pad0[0x328];
    float fWindMagnitude;   // src: PDB 1.10.155
};

extern ShadowSceneNode *DAT_146721b70;

void FUN_140696160(BSTreeManager *treeManager, float afWindStrength)
{
    float windMagnitude = afWindStrength * 0.1f * 0.1f;
    float clamped = windMagnitude > 0.1f ? 0.1f : windMagnitude;
    treeManager->fWindStrength = clamped < 0.0f ? 0.0f : clamped;
    DAT_146721b70->fWindMagnitude = afWindStrength;
}
}   // namespace f4m_140696160
