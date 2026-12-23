// src/f4staging/f4blk_1424d0000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1424d5350
namespace f4m_1424d5350 {
// AngleSinCosArc::GetAngleLength: the angle swept from Start to End going in Dir, in radians (0 to 2 pi).

// src: PC_PDB_2019 (layout)
struct AngleSinCos
{
    float fCos;     // 00
    float fSin;     // 04

    float GetAngle() const { return atan2f(fSin, fCos); }
    AngleSinCos operator-(const AngleSinCos& arOther) const
    {
        AngleSinCos kResult;
        kResult.fCos = fCos * arOther.fCos + fSin * arOther.fSin;
        kResult.fSin = fSin * arOther.fCos - fCos * arOther.fSin;
        return kResult;
    }
};

// src: PC_PDB_2019 (layout)
enum ANGLE_DIRECTION
{
    ANGLE_DIRECTION_INCREASING = 0,
    ANGLE_DIRECTION_DECREASING = 1
};

// src: PC_PDB_2019 (layout)
struct AngleSinCosArc
{
    AngleSinCos Start;          // 00
    AngleSinCos End;            // 08
    ANGLE_DIRECTION Dir;        // 10

    float GetAngleLength() const;
};

extern float DAT_1438a3e40;     // 2 pi, a writable global

// src: PC_PDB_2019 0x1424d5350
float AngleSinCosArc::GetAngleLength() const
{
    const float fAngle = (End - Start).GetAngle();
    float fResult;
    if (Dir == ANGLE_DIRECTION_INCREASING)
        fResult = fAngle >= 0.0f ? fAngle : DAT_1438a3e40 + fAngle;
    else
        fResult = fAngle < 0.0f ? -fAngle : DAT_1438a3e40 - fAngle;
    return fResult;
}
}   // namespace f4m_1424d5350

// @f4 0x1424d5590
namespace f4m_1424d5590 {
enum ANGLE_DIRECTION
{
    AD_NONE = -1,
    AD_CCW = 0,
    AD_CW = 1,
    AD_COUNT = 2
};

struct AngleSinCos
{
    float fCos;
    float fSin;

    void FUN_1424d52a0();
};

struct AngleSinCosArc
{
    AngleSinCos Start;
    AngleSinCos End;
    ANGLE_DIRECTION Dir;

    void FUN_1424d5590(AngleSinCos& arOutMidAngle) const;
};

extern float DAT_1438ad3a0;
extern float DAT_1438ad3a4;

void AngleSinCosArc::FUN_1424d5590(AngleSinCos& arOutMidAngle) const
{
    arOutMidAngle.fCos = End.fCos;
    arOutMidAngle.fSin = End.fSin;
    float fCos = arOutMidAngle.fCos;
    float fSin = arOutMidAngle.fSin;
    arOutMidAngle.fCos = fCos * Start.fCos + fSin * Start.fSin;
    arOutMidAngle.fSin = fSin * Start.fCos - fCos * Start.fSin;

    int iQuadrant = 0;
    if (arOutMidAngle.fSin < 0.0f)
    {
        iQuadrant = 3;
    }
    if (arOutMidAngle.fCos < 0.0f)
    {
        iQuadrant ^= 1;
    }

    bool bFlip = (iQuadrant >= 2) == (Dir == AD_CCW);
    arOutMidAngle.FUN_1424d52a0();
    if (bFlip)
    {
        float fOldCos = arOutMidAngle.fCos;
        float fOldSin = arOutMidAngle.fSin;
        arOutMidAngle.fCos = DAT_1438ad3a0 * fOldCos - DAT_1438ad3a4 * fOldSin;
        arOutMidAngle.fSin = DAT_1438ad3a0 * fOldSin + DAT_1438ad3a4 * fOldCos;
    }

    float fMidCos = arOutMidAngle.fCos;
    float fMidSin = arOutMidAngle.fSin;
    arOutMidAngle.fCos = fMidCos * Start.fCos - fMidSin * Start.fSin;
    arOutMidAngle.fSin = fMidCos * Start.fSin + fMidSin * Start.fCos;
}
}   // namespace f4m_1424d5590
