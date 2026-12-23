// src/f4staging/f4blk_140e00000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x140e011c0
namespace f4m_140e011c0 {
// src: PC_PDB_2019 0x140e011c0
extern const float DAT_145ac7024; // DEG_360
extern const float DAT_143794570; // TWOPI

class NiPoint3
{
public:
    float GetZAngleFromVector() const;
    float x, y, z;
};

class __declspec(align(16)) NiPoint3A
{
public:
    NiPoint3A(__m128 v) : m_v(v) {}
    NiPoint3A operator-(const NiPoint3A& rhs) const { return NiPoint3A(_mm_sub_ps(m_v, rhs.m_v)); }
    operator NiPoint3() const
    {
        NiPoint3 p;
        p.x = _mm_cvtss_f32(m_v);
        p.y = _mm_cvtss_f32(_mm_shuffle_ps(m_v, m_v, 0x55));
        p.z = _mm_cvtss_f32(_mm_shuffle_ps(m_v, m_v, 0xaa));
        return p;
    }
    __m128 m_v;
};

extern BSFixedString DAT_1458d5188; // staggerDirection
extern BSFixedString DAT_1458d5308; // iStaggerDirection

class IAnimationGraphManagerHolder
{
public:
    bool SetGraphVariable(const BSFixedString& arName, float afValue);
    bool FUN_14081d3f0(const BSFixedString& arName, int aiValue); // SetGraphVariable(int)
};

class AIProcess
{
public:
    void FUN_140e3ba60(float afMagnitude); // AIProcess::SetStaggerMagnitude
};

class TESObjectREFR
{
public:
    virtual void vf000();
    char pad08[0x40];
    IAnimationGraphManagerHolder kGraphHolder;  // +0x48
    char pad49[0x87];
    NiPoint3A kLocation;                        // +0xd0
};

class Actor : public TESObjectREFR
{
public:
    float GetHeading() const { return (*(float (**)(const Actor*))((*(char**)this) + 0x638))(this); } // slot 199
    void SetHitDirection(TESObjectREFR* apSource);
    char padE0[0x220];
    AIProcess* pCurrentProcess;                 // +0x300
};

void Actor::SetHitDirection(TESObjectREFR* apSource)
{
    AIProcess* pProcess = pCurrentProcess;
    if (pProcess)
    {
        float fDirection = 0.0f;
        if (apSource)
        {
            NiPoint3 vec = apSource->kLocation - kLocation;
            if (vec.x != 0.0f || vec.y != 0.0f)
            {
                float fAngle = vec.GetZAngleFromVector();
                fDirection = fmodf(GetHeading() - fAngle, DAT_145ac7024);
                if (fDirection < 0.0f)
                    fDirection += DAT_145ac7024;
                fDirection /= DAT_143794570;
            }
        }
        pProcess->FUN_140e3ba60(fDirection);
        kGraphHolder.SetGraphVariable(DAT_1458d5188, fDirection);
        kGraphHolder.FUN_14081d3f0(DAT_1458d5308, (int)(fDirection * 4.0f + 0.5f) % 4);
    }
}
}   // namespace f4m_140e011c0
