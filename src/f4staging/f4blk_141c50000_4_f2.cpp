// src/f4staging/f4blk_141c50000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c54860
namespace f4m_141c54860 {
class NiQuaternion {
public:
    bool operator==(const NiQuaternion& q) const
    {
        return m_fW == q.m_fW && m_fX == q.m_fX && m_fY == q.m_fY && m_fZ == q.m_fZ;
    }
    float m_fW, m_fX, m_fY, m_fZ;
};

bool FUN_141617170(const NiQuaternion& q0, const NiQuaternion& q1);

class NiAnimationKey {
public:
    float m_fTime;
};

class NiRotKey : public NiAnimationKey {
protected:
    static bool Equal(const NiAnimationKey& key0, const NiAnimationKey& key1);
public:
    NiQuaternion m_quat;
};

class NiTCBRotKey : public NiRotKey {
protected:
    static bool Equal(const NiAnimationKey& key0, const NiAnimationKey& key1);
public:
    float m_fTension;
    float m_fContinuity;
    float m_fBias;
    NiQuaternion m_A;
    NiQuaternion m_B;
};

// src: PC_PDB_2019 0x141c54860
bool NiTCBRotKey::Equal(const NiAnimationKey& key0, const NiAnimationKey& key1)
{
    if (!NiRotKey::Equal(key0, key1))
        return false;

    const NiTCBRotKey& tcb0 = (const NiTCBRotKey&)key0;
    const NiTCBRotKey& tcb1 = (const NiTCBRotKey&)key1;

    return tcb0.m_fTension == tcb1.m_fTension &&
        tcb0.m_fContinuity == tcb1.m_fContinuity &&
        tcb0.m_fBias == tcb1.m_fBias &&
        tcb0.m_A == tcb1.m_A &&
        FUN_141617170(tcb0.m_B, tcb1.m_B);
}
}   // namespace f4m_141c54860
