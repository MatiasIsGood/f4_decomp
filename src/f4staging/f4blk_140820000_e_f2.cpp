// src/f4staging/f4blk_140820000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14082ec30
namespace f4m_14082ec30 {
// src: PC_PDB_2019 0x14082ec30

class NiQuaternion
{
public:
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;

    NiQuaternion operator-() const;
};

class TransitionState
{
public:
    static void CorrectQuaternion(NiQuaternion& arQuat1, NiQuaternion const& arQuat2);
};

void TransitionState::CorrectQuaternion(NiQuaternion& arQuat1, NiQuaternion const& arQuat2)
{
    float dot = arQuat1.m_fW * arQuat2.m_fW
              + arQuat1.m_fX * arQuat2.m_fX
              + arQuat1.m_fY * arQuat2.m_fY
              + arQuat1.m_fZ * arQuat2.m_fZ;

    if (dot < 0.0f)
        arQuat1 = -arQuat1;
}
}   // namespace f4m_14082ec30
