// src/f4staging/f4blk_141290000_b_f2_mnipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x14129b060
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14129b060 {
// FUN_14129b060: BinarySearch for the loading-screen preview offset whose projected point reaches the right screen edge.
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class NiCamera {
public:
    void WorldPtToScreenPtNoClip(const NiPoint3&, float&, float&, float) const;
};
struct LoadingPreviewState {
    unsigned char previewState[0x1b0];
    NiCamera* camera;
    float offsetX;
};
extern float DAT_1438083c0;
struct LoadingScreenRightEdge {
    const NiPoint3& origin;
    const LoadingPreviewState& bounds;
    LoadingPreviewState* const& preview;
    int operator()(float offset) const {
        NiPoint3 point = NiPoint3(offset + bounds.offsetX, 0, 0) + origin;
        float screenX = 0, screenY = 0;
        preview->camera->WorldPtToScreenPtNoClip(point, screenX, screenY, 1e-5f);
        return screenX >= DAT_1438083c0 ? int(screenX > DAT_1438083c0) : -1;
    }
};

template<class Eval> float BinarySearch(float, float, float, const Eval&);
// src: PC_PDB_2019 0x14129b060 (sibling of 0x14129ad90)
template<> float BinarySearch(float aMin, float aMax, float aGranularity, const LoadingScreenRightEdge& arEval)
{
    while (aMax - aMin > aGranularity) {
        float midpoint = (aMin + aMax) * 0.5f;
        int side = arEval(midpoint);
        if (side < 0) aMin = midpoint;
        else if (side > 0) aMax = midpoint;
        else aMax = aMin = midpoint;
    }
    return (aMin + aMax) * 0.5f;
}
}   // namespace f4m_14129b060
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
