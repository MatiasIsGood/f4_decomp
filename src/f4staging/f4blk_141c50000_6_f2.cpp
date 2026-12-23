// src/f4staging/f4blk_141c50000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c56db0
namespace f4m_141c56db0 {
// src: PC_PDB_2019 0x141c56db0
class NiInterpScalar
{
public:
    static void AdjustBezier(float fLastValue, float fLastTime, float& fLastOut,
        float fNextValue, float fNextTime, float& fNextIn, float fNewTime, float,
        float& fNewIn, float& fNewOut);
};

void NiInterpScalar::AdjustBezier(float fLastValue, float fLastTime,
    float& fLastOut, float fNextValue, float fNextTime, float& fNextIn,
    float fNewTime, float, float& fNewIn, float& fNewOut)
{
    // Find the coefficients of a cubic polynomial that fits the given values and slopes.
    float fOldDeltaX = fNextValue - fLastValue;
    float fOldDeltaT = fNextTime - fLastTime;
    float fNewDeltaTA = fNewTime - fLastTime;
    float fNewDeltaTB = fNextTime - fNewTime;

    // Calculate normalized time.
    float t = fNewDeltaTA / fOldDeltaT;

    float a = -2.0f * fOldDeltaX + fLastOut + fNextIn;
    float b = 3.0f * fOldDeltaX - 2.0f * fLastOut - fNextIn;

    // Calculate the tangent at the new key.
    fNewIn = (((3.0f * a * t + 2.0f * b) * t + fLastOut) / fOldDeltaT);

    // Normalize the in and out tangents.
    fNewOut = fNewIn * fNewDeltaTB;
    fNewIn *= fNewDeltaTA;

    // Renormalize the last and next tangents.
    fLastOut *= fNewDeltaTA / fOldDeltaT;
    fNextIn *= fNewDeltaTB / fOldDeltaT;
}
}   // namespace f4m_141c56db0
