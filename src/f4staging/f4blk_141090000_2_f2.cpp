// src/f4staging/f4blk_141090000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x141092190
namespace f4m_141092190 {
// addr: 0x141092190
// src: public symbol PC_PDB_2019 0x141092190
// CombatTargetLocation::CheckPoint(arTargetLocation, arPoint, afAngleMult)

class NiPoint3_141092190
{
public:
    float x;
    float y;
    float z;

    NiPoint3_141092190() {}
    NiPoint3_141092190(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3_141092190(const NiPoint3_141092190& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
    NiPoint3_141092190& operator=(const NiPoint3_141092190& rhs) { x = rhs.x; y = rhs.y; z = rhs.z; return *this; }

    NiPoint3_141092190 operator-(const NiPoint3_141092190& rhs) const { return NiPoint3_141092190(x - rhs.x, y - rhs.y, z - rhs.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
};

struct CombatTargetLocationAngle_141092190
{
    float unk00[4];
};

class CombatTargetLocation_141092190
{
public:
    // CombatTargetLocation::CheckPoint
    bool FUN_141092190(const NiPoint3_141092190& arTargetLocation, const NiPoint3_141092190& arPoint, float afAngleMult) const;
    // CombatTargetLocation::CheckAngle
    bool FUN_141092220(const NiPoint3_141092190& arTargetLocation, const NiPoint3_141092190& arPoint, float afAngleMult) const;

    unsigned long long unk00;
    unsigned long long unk08;
    unsigned int hTarget;
    unsigned int uiTargetID;
    CombatTargetLocationAngle_141092190 Angle;
    NiPoint3_141092190 LocationOffset;
    unsigned int unk34;
};

bool CombatTargetLocation_141092190::FUN_141092190(const NiPoint3_141092190& arTargetLocation, const NiPoint3_141092190& arPoint, float afAngleMult) const
{
    if ((arPoint - arTargetLocation).SqrLength() <= LocationOffset.SqrLength())
        return FUN_141092220(arTargetLocation, arPoint, afAngleMult);
    return false;
}
}   // namespace f4m_141092190

// @f4 0x141092220
namespace f4m_141092220 {
// src: PC_PDB_2019 0x141092220
// CombatTargetLocation::CheckAngle

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    float GetZAngleFromVector() const;
};

float GetAngleDelta(float afAngle1, float afAngle2);


class CombatObject {
public:
    virtual ~CombatObject();
    unsigned int unk08;
    unsigned int unk0C;
};

class CombatTargetLocation : public CombatObject {
public:
    unsigned long long unk10;
    float fAngle;
    float fAngleTolerance;

    bool CheckAngle(const NiPoint3& arTargetLocation, const NiPoint3& arPoint, float afAngleMult) const;
};

bool CombatTargetLocation::CheckAngle(const NiPoint3& arTargetLocation, const NiPoint3& arPoint, float afAngleMult) const
{
    bool bResult = false;
    NiPoint3 kDiff;
    kDiff.x = arPoint.x - arTargetLocation.x;
    kDiff.y = arPoint.y - arTargetLocation.y;
    kDiff.z = arPoint.z - arTargetLocation.z;
    float fAngle2;
    if (kDiff.x == 0.0f && kDiff.y == 0.0f)
        fAngle2 = fAngle;
    else
        fAngle2 = kDiff.GetZAngleFromVector();
    float fDelta = GetAngleDelta(fAngle2, fAngle);
    if (fAngleTolerance * 0.5f * afAngleMult > fabsf(fDelta))
        bResult = true;
    return bResult;
}
}   // namespace f4m_141092220
