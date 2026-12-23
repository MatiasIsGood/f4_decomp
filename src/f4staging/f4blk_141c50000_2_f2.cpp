// src/f4staging/f4blk_141c50000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c520a0
namespace f4m_141c520a0 {
class NiQuaternion
{
public:
    NiQuaternion& operator=(const NiQuaternion& quat) { w = quat.w; x = quat.x; y = quat.y; z = quat.z; return *this; }

    float w, x, y, z;
};

class NiAnimationKey
{
protected:
    float time;         // 0x00
};
class NiRotKey : public NiAnimationKey
{
protected:
    NiQuaternion rotation;      // 0x04
};
class NiStepRotKey : public NiRotKey
{
protected:
    static void Interpolate(float fraction, const NiAnimationKey* startKey, const NiAnimationKey* endKey, void* result);
};

// src: TABLE (Interpolate slot of the interpolation table of the animation keys; the other functions of the class are in the same row)
void NiStepRotKey::Interpolate(float fraction, const NiAnimationKey* startKey, const NiAnimationKey* endKey, void* result)
{
    if (fraction < 1.0f)
        *static_cast<NiQuaternion*>(result) = static_cast<const NiStepRotKey*>(startKey)->rotation;
    else
        *static_cast<NiQuaternion*>(result) = static_cast<const NiStepRotKey*>(endKey)->rotation;
}
}   // namespace f4m_141c520a0

// @f4 0x141c529b0
namespace f4m_141c529b0 {
// src: PC_PDB_2019 0x141c529b0

class NiAnimationKey
{
public:
    float m_fTime;
};

class NiFloatKey : public NiAnimationKey
{
public:
    float m_fValue;

protected:
    static bool Equal(const NiAnimationKey& key0, const NiAnimationKey& key1);
};

class NiTCBFloatKey : public NiFloatKey
{
public:
    float m_fTension;
    float m_fContinuity;
    float m_fBias;
    float m_fDS;
    float m_fDD;

protected:
    static bool Equal(const NiAnimationKey& key0, const NiAnimationKey& key1);
};

// Two TCB float keys are equal when the base float key matches and every
// tension/continuity/bias parameter and derived tangent matches.
bool NiTCBFloatKey::Equal(const NiAnimationKey& key0, const NiAnimationKey& key1)
{
    if (!NiFloatKey::Equal(key0, key1))
        return false;

    const NiTCBFloatKey& tcb0 = static_cast<const NiTCBFloatKey&>(key0);
    const NiTCBFloatKey& tcb1 = static_cast<const NiTCBFloatKey&>(key1);

    return tcb0.m_fTension == tcb1.m_fTension
        && tcb0.m_fContinuity == tcb1.m_fContinuity
        && tcb0.m_fBias == tcb1.m_fBias
        && tcb0.m_fDS == tcb1.m_fDS
        && tcb0.m_fDD == tcb1.m_fDD;
}
}   // namespace f4m_141c529b0
