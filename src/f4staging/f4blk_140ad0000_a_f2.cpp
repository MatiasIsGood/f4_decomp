// src/f4staging/f4blk_140ad0000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x140ada560
namespace f4m_140ada560 {
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    float GetUnclampedZAngleFromVector() const;

    float x, y, z;
};

class NiPoint3A
{
public:
    union
    {
        __m128 m_v;
        struct { float x, y, z, w; };
    };
    NiPoint3A operator-(const NiPoint3A& arPt) const
    {
        NiPoint3A result;
        result.m_v = _mm_sub_ps(m_v, arPt.m_v);
        return result;
    }
    operator NiPoint3() const { return NiPoint3(x, y, z); }
};

class Actor
{
public:
    char pad[0xd0];
    NiPoint3A location;
};

template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class PlayerCamera
{
public:
    char pad[0x194];
    float fYaw;
};

extern PlayerCamera* DAT_1458ceb28;
extern Actor* DAT_145aa4388;

float GetAngleDelta(float afAngle1, float afAngle2);

class HUDTargetHealthModel
{
public:
    float GetAngleDeltaToPlayer(const NiPointer<Actor>& arspActor) const;
};

// src: PC_PDB_2019 0x140ada560
float HUDTargetHealthModel::GetAngleDeltaToPlayer(const NiPointer<Actor>& arspActor) const
{
    float fResult = 0.0f;
    float fAngle = 0.0f;
    bool bHasDir = false;
    {
        NiPoint3 movedir = arspActor->location - DAT_145aa4388->location;
        if (movedir.x != 0.0f || movedir.y != 0.0f)
        {
            fAngle = movedir.GetUnclampedZAngleFromVector();
            bHasDir = true;
        }
    }
    if (bHasDir)
        fResult = GetAngleDelta(DAT_1458ceb28->fYaw, fAngle);
    return fResult;
}
}   // namespace f4m_140ada560
