// src/f4staging/f4blk_141cd0000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cmath>

// @f4 0x141cdc830
namespace f4m_141cdc830 {
class NiPoint2 {
public:
    float x;
    float y;

    NiPoint2() {}
    NiPoint2(float afX, float afY) : x(afX), y(afY) {}

    NiPoint2& operator*=(float afScale) {
        x *= afScale;
        y *= afScale;
        return *this;
    }

    NiPoint2& operator+=(const NiPoint2& akOther) {
        x += akOther.x;
        y += akOther.y;
        return *this;
    }
};

namespace BSRandom {
float FloatTwoPi();
}

namespace BSProceduralGeometry {
namespace Lightning {

// src: PC_PDB_2019 0x141cdc830
void OffsetHelper(
    NiPoint2* apOffsets,
    unsigned short ausLeftIndex,
    unsigned short ausRightIndex,
    float afMagnitude) {
    float fAngle = BSRandom::FloatTwoPi();
    NiPoint2 offset;
    offset.x = cosf(fAngle) * afMagnitude;
    offset.y = sinf(fAngle) * afMagnitude;

    unsigned short usSpan = static_cast<unsigned short>(ausRightIndex - ausLeftIndex);
    NiPoint2* pBase = apOffsets + ausLeftIndex;
    float fInvSpan = 1.0f / static_cast<float>(usSpan);
    for (unsigned short i = 1; i < usSpan; ++i) {
        NiPoint2 kScaled = offset;
        float fWeight = 1.0f - fabsf(static_cast<float>(i) * fInvSpan - 0.5f) * 2.0f;
        kScaled *= fWeight;
        pBase[i] += kScaled;
    }

    unsigned short usMidIndex = static_cast<unsigned short>(ausLeftIndex + (usSpan >> 1));
    if (usMidIndex + 1 < ausRightIndex) {
        float fNextMagnitude = afMagnitude * 0.5f;
        OffsetHelper(apOffsets, ausLeftIndex, usMidIndex, fNextMagnitude);
        OffsetHelper(apOffsets, usMidIndex, ausRightIndex, fNextMagnitude);
    }
}

} // namespace Lightning
} // namespace BSProceduralGeometry
}   // namespace f4m_141cdc830
