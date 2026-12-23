// src/f4staging/f4blk_141bb0000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x141bb7110
namespace f4m_141bb7110 {
// src: PC_PDB_2019 (NiParticles, 0x170 bytes; only the fade distances are needed here)
class NiParticles
{
public:
    float ComputeParticleDistanceFadeSettings(const NiPoint3& aCameraPos, const NiPoint3& aParticlePos) const;

    unsigned char pad_0000[0x168];   // BSGeometry base and the particle data pointer
    unsigned short sFarFadeBegin;    // +0x168
    unsigned short sFarFadeEnd;      // +0x16a
    unsigned short sNearFadeBegin;   // +0x16c
    unsigned short sNearFadeEnd;     // +0x16e
};

// NiParticles::ComputeParticleDistanceFadeSettings: the particles' opacity (0 to 1) at the camera's distance, from the
// near and far fade distances (a far fade only applies when sFarFadeEnd is set).
// src: PC_PDB_2019 0x141bb7110
float NiParticles::ComputeParticleDistanceFadeSettings(const NiPoint3& aCameraPos, const NiPoint3& aParticlePos) const
{
    float fDX = aCameraPos.x - aParticlePos.x;
    float fDY = aCameraPos.y - aParticlePos.y;
    float fDZ = aCameraPos.z - aParticlePos.z;
    float fDistanceSq = fDX * fDX;
    fDistanceSq += fDY * fDY;
    fDistanceSq += fDZ * fDZ;
    float fDistance = sqrtf(fDistanceSq);

    float fFarFadeBegin = sFarFadeBegin;
    float fFarFadeEnd = sFarFadeEnd;
    float fNearFadeBegin = sNearFadeBegin;
    float fNearFadeEnd = sNearFadeEnd;

    float fFade = 1.0f;
    if ((fDistance >= fFarFadeBegin && fFarFadeEnd > 0.0f) || !(fDistance > fNearFadeEnd))
        fFade = 0.0f;
    else if (fDistance >= fFarFadeEnd && fFarFadeEnd > 0.0f)
        fFade -= (fDistance - fFarFadeEnd) / (fFarFadeBegin - fFarFadeEnd);
    else if (!(fDistance > fNearFadeBegin))
        fFade = (fDistance - fNearFadeEnd) / (fNearFadeBegin - fNearFadeEnd);
    return fFade;
}
}   // namespace f4m_141bb7110

// @f4 0x141bb7ba0
namespace f4m_141bb7ba0 {
// src: PC_PDB_2019 0x141bb7ba0
class NiPoint3
{
public:
    float x, y, z;

    NiPoint3 operator-(const NiPoint3& rhs) const
    {
        NiPoint3 result(*this);
        result.x -= rhs.x;
        result.y -= rhs.y;
        result.z -= rhs.z;
        return result;
    }

    float Length() const { return sqrtf(x * x + y * y + z * z); }

    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};
class NiBound
{
public:
    NiPoint3 center;
    float fRadius;
    void Set(const NiPoint3& pos, float radius)
    {
        center = pos;
        fRadius = radius;
    }
};
class NiTransform
{
public:
    float rotate[3][4];
    NiPoint3 translate;
    float scale;
};
class NiAVObject
{
public:
    virtual void UpdateWorldBound();
    unsigned char beforeWorld[0x68];
    NiTransform world;
    NiBound worldBound;
    unsigned char remaining[0x60];
};
template<class T> class NiPointer { T* ptr; };
template<class T> class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
    T* data;
    unsigned short capacity, freeIndex, size, growth;
};
class NiNode : public NiAVObject
{
protected:
    NiTObjectArray<NiPointer<NiAVObject> > children;
    unsigned char tail[8];
};
template<class T, class Owner> class NiTFlags { T bits; };
class NiBillboardNode : public NiNode
{
public:
    virtual void UpdateWorldBound();
    NiTFlags<unsigned short, NiBillboardNode> m_uFlags;
    unsigned char tail[14];
};
static_assert(sizeof(NiBillboardNode) == 0x150, "NiBillboardNode layout");

void NiBillboardNode::UpdateWorldBound()
{
    if (children.size)
    {
        float distance = (worldBound.center - world.translate).Length();
        worldBound.Set(world.translate, worldBound.fRadius + distance);
    }
}
}   // namespace f4m_141bb7ba0
