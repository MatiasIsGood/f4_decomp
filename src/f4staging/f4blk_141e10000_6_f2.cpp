// src/f4staging/f4blk_141e10000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141e16eb0
namespace f4m_141e16eb0 {
// bhkQuadOrientationController::CalculatePitchAndRollImpl  // src: PC_PDB_2019 0x141e16eb0

extern "C" const float DAT_142c846dc;
extern "C" const float DAT_142d3a628;

class bhkCharacterController
{
public:
    char pad0[0x300];
    unsigned int uiFlags;      // 0x300
    char pad1[0x30];
    float fPitchAngle;         // 0x334
    float fRollAngle;          // 0x338
    float fPitchMult;          // 0x33c
};

class bhkQuadOrientationController
{
    // ComputeTiltUsingSupport  // src: PC_PDB_2019
    float ComputeTiltUsingSupport(bhkCharacterController& arCharCon, int indexA, int indexB,
                                  float angle, float mult, float maxAngle);
    // CalculatePitchAndRollImpl  // src: PC_PDB_2019 0x141e16eb0
    virtual void CalculatePitchAndRollImpl(bhkCharacterController& arCharCon);
};

void bhkQuadOrientationController::CalculatePitchAndRollImpl(bhkCharacterController& arCharCon)
{
    unsigned int flags = arCharCon.uiFlags;
    unsigned char pitchFlag = (unsigned char)(flags >> 25);
    bool bCharConStatic = ((flags >> 17) & 1) != 0;

    if ((pitchFlag & 1) != 0)
    {
        float fMult = arCharCon.fPitchMult;
        float fAngle = arCharCon.fPitchAngle;
        float fMaxAngle = DAT_142c846dc;
        arCharCon.fPitchAngle = ComputeTiltUsingSupport(arCharCon, 0, 1, fAngle, fMult, fMaxAngle);
    }
    else if (!bCharConStatic)
    {
        float fPitchAngle = arCharCon.fPitchAngle;
        if (fPitchAngle != 0.0f)
            arCharCon.fPitchAngle = fPitchAngle - fPitchAngle * arCharCon.fPitchMult;
    }

    unsigned char rollFlag = (unsigned char)(arCharCon.uiFlags >> 26);
    if ((rollFlag & 1) != 0)
    {
        float fMult = arCharCon.fPitchMult;
        float fAngle = arCharCon.fRollAngle;
        float fMaxAngle = DAT_142d3a628;
        arCharCon.fRollAngle = ComputeTiltUsingSupport(arCharCon, 2, 3, fAngle, fMult, fMaxAngle);
    }
    else if (!bCharConStatic)
    {
        float fRollAngle = arCharCon.fRollAngle;
        if (fRollAngle != 0.0f)
            arCharCon.fRollAngle = fRollAngle - fRollAngle * arCharCon.fPitchMult;
    }
}
}   // namespace f4m_141e16eb0
