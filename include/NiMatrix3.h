// NiMatrix3.h: the engine's 3x3 rotation matrix (10 Dec 2026, kit 2026-12-10.2; RedWatchWanderer's request). Layout from
// PC_PDB_2019: class NiMatrix3, 48 bytes, NiPoint4 m_pEntry[3] (each row padded to 16 bytes). The members are those the shared
// map names, declared out of line at their addresses; operator*(const NiPoint3&) is inline, the body of its kept copy
// 0x14000a490 (it multiplies the point by the three entries as columns). Inline bodies for the others (Transpose and Inverse
// have kept copies) are welcome with a byte proof.
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiPoint4.h"

class NiMatrix3 {
public:
    NiPoint3 operator*(const NiPoint3& pt) const {                                      // kept copy 0x14000a490
        NiPoint3 kResult;
        kResult.x = m_pEntry[0].v.x * pt.x + m_pEntry[1].v.x * pt.y + m_pEntry[2].v.x * pt.z;
        kResult.y = m_pEntry[0].v.y * pt.x + m_pEntry[1].v.y * pt.y + m_pEntry[2].v.y * pt.z;
        kResult.z = m_pEntry[0].v.z * pt.x + m_pEntry[1].v.z * pt.y + m_pEntry[2].v.z * pt.z;
        return kResult;
    }
    NiMatrix3 operator*(const NiMatrix3& mat) const;                                   // 0x14013e380
    NiMatrix3 Transpose() const;                                                       // 0x14013f260
    NiMatrix3& Transpose(NiMatrix3& kTranspose) const;                                 // 0x14013f2c0
    NiMatrix3 TransposeTimes(const NiMatrix3& mat) const;                              // 0x141b91df0
    bool Inverse(NiMatrix3& kInverse) const;                                           // 0x140244840
    float Determinant();                                                               // 0x141b92c90
    bool CloseEnough(const NiMatrix3& mat, float fEps) const;                          // 0x14026fea0
    void MultiplyTranspose(const NiPoint3& kPt, NiPoint3& kResult) const;              // 0x1401e0850
    void MultiplyTranspose(const NiPoint3A& kPt, NiPoint3A& kResult) const;            // 0x14055a5e0
    void MakeXRotation(float fAngle);                                                  // 0x1403db720
    void MakeYRotation(float fAngle);                                                  // 0x1402bf470
    void MakeZRotation(float fAngle);                                                  // 0x140187f70
    void MakeRotation(float fAngle, float x, float y, float z);                        // 0x14027f2b0
    void FromEulerAnglesXYZ(float fXAngle, float fYAngle, float fZAngle);              // 0x141b90da0
    void FromEulerAnglesXZY(float fXAngle, float fZAngle, float fYAngle);              // 0x141b91080
    void FromEulerAnglesYXZ(float fYAngle, float fXAngle, float fZAngle);              // 0x141b91340
    void FromEulerAnglesYZX(float fYAngle, float fZAngle, float fXAngle);              // 0x141b91600
    void FromEulerAnglesZXY(float fZAngle, float fXAngle, float fYAngle);              // 0x141b92840
    void FromEulerAnglesZYX(float fZAngle, float fYAngle, float fXAngle);              // 0x141b918e0
    bool ToEulerAnglesXYZ(float& rfXAngle, float& rfYAngle, float& rfZAngle) const;    // 0x141b906a0
    bool ToEulerAnglesXZY(float& rfXAngle, float& rfZAngle, float& rfYAngle) const;    // 0x141b907b0
    bool ToEulerAnglesYXZ(float& rfYAngle, float& rfXAngle, float& rfZAngle) const;    // 0x141b908b0
    bool ToEulerAnglesZXY(float& rfZAngle, float& rfXAngle, float& rfYAngle) const;    // 0x141b926f0
    bool ToEulerAnglesZYX(float& rfZAngle, float& rfYAngle, float& rfXAngle) const;    // 0x141b90ac0
    bool SlowToEulerAngleXYZ(NiPoint3& kAngles) const;                                 // 0x141b90bc0
    bool SlowToEulerAngleZXY(NiPoint3& kAngles) const;                                 // 0x141b90cb0
    void ExtractAngleAndAxis(float& fAngle, float& fX, float& fY, float& fZ) const;    // 0x141b90350
    void TransformVectors(unsigned short usVerts, const NiPoint3* pkInVec, NiPoint3* pkOutVec) const;   // 0x141b92600
    void EigenSolveSymmetric(float afEigenvalue[3], NiPoint3 akEigenvector[3]);        // 0x141b92610

    NiPoint4 m_pEntry[3];   // 0x0
};
