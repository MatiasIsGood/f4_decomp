// src/f4staging/f4blk_141bf0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x141bfd8f0
namespace f4m_141bfd8f0 {
struct Vec3_141bfd8f0
{
    float x, y, z;
};

struct Shape_141bfd8f0
{
    char pad00[0x30];
    Vec3_141bfd8f0 origin;          // 0x30

    void FUN_141bfd8f0(const Vec3_141bfd8f0* point, const Vec3_141bfd8f0* dir, void* a, void* b);
};

void FUN_141bfd160(Shape_141bfd8f0* self, uint32_t i, uint32_t j, uint32_t k,
                   const Vec3_141bfd8f0* point, const Vec3_141bfd8f0* dir, Vec3_141bfd8f0* rel,
                   void* a, void* b);

void Shape_141bfd8f0::FUN_141bfd8f0(const Vec3_141bfd8f0* point, const Vec3_141bfd8f0* dir, void* a, void* b)
{
    Vec3_141bfd8f0 v;
    v.x = point->x - origin.x;
    v.y = point->y - origin.y;
    v.z = point->z - origin.z;
    if (dir->y * v.x >= dir->x * v.y)
    {
        if (v.x * dir->z >= dir->x * v.z)
            FUN_141bfd160(this, 0, 1, 2, point, dir, &v, a, b);
        else
            FUN_141bfd160(this, 2, 0, 1, point, dir, &v, a, b);
    }
    else
    {
        if (v.y * dir->z >= dir->y * v.z)
            FUN_141bfd160(this, 1, 2, 0, point, dir, &v, a, b);
        else
            FUN_141bfd160(this, 2, 0, 1, point, dir, &v, a, b);
    }
}
}   // namespace f4m_141bfd8f0

// @f4 0x141bfdd70
namespace f4m_141bfdd70 {
// An oriented box: centre, three unit axes and the half extent along each axis.
class NiBox {
public:
    NiPoint3 m_kCenter;
    NiPoint3 m_akAxis[3];
    float m_afExtent[3];
};

// Clamps a point given in box coordinates to the box, adding the squared distance it moved to rfSqrDistance.
// src: PC_PDB_2019 0x141bfdd70
void Case000(const NiBox& kBox, NiPoint3& rkPnt, float& rfSqrDistance)
{
    float fDelta;

    if (!(-kBox.m_afExtent[0] <= rkPnt.x)) {
        fDelta = rkPnt.x + kBox.m_afExtent[0];
        rfSqrDistance += fDelta * fDelta;
        rkPnt.x = -kBox.m_afExtent[0];
    } else if (rkPnt.x > kBox.m_afExtent[0]) {
        fDelta = rkPnt.x - kBox.m_afExtent[0];
        rfSqrDistance += fDelta * fDelta;
        rkPnt.x = kBox.m_afExtent[0];
    }

    if (!(-kBox.m_afExtent[1] <= rkPnt.y)) {
        fDelta = rkPnt.y + kBox.m_afExtent[1];
        rfSqrDistance += fDelta * fDelta;
        rkPnt.y = -kBox.m_afExtent[1];
    } else if (rkPnt.y > kBox.m_afExtent[1]) {
        fDelta = rkPnt.y - kBox.m_afExtent[1];
        rfSqrDistance += fDelta * fDelta;
        rkPnt.y = kBox.m_afExtent[1];
    }

    if (!(-kBox.m_afExtent[2] <= rkPnt.z)) {
        fDelta = rkPnt.z + kBox.m_afExtent[2];
        rfSqrDistance += fDelta * fDelta;
        rkPnt.z = -kBox.m_afExtent[2];
    } else if (rkPnt.z > kBox.m_afExtent[2]) {
        fDelta = rkPnt.z - kBox.m_afExtent[2];
        rfSqrDistance += fDelta * fDelta;
        rkPnt.z = kBox.m_afExtent[2];
    }
}
}   // namespace f4m_141bfdd70

// @f4 0x141bfde70
namespace f4m_141bfde70 {
// src: PC_PDB_2019 0x141bfde70

class NiBoxBV;

class NiCapsuleBV
{
public:
    uint8_t unk00[0x3c];
    float m_fRadius;    // +0x3c

    float GetRadius() const { return m_fRadius; }
};

class NiIntersector
{
public:
    NiIntersector(float fMaxTime, float fDerivativeTimeStep, float fPseudodistanceThreshold, int iMaxIterations);
    virtual ~NiIntersector();

    uint8_t unk08[0x38];
};

class NiBoxCapsuleIntersector : public NiIntersector
{
public:
    NiBoxCapsuleIntersector(const NiBoxBV& kBox, const NiCapsuleBV& kCapsule, float fMaxTime,
        float fDerivativeTimeStep, float fPseudodistanceThreshold, int iMaxIterations);
    virtual ~NiBoxCapsuleIntersector();

    const NiBoxBV& m_kBox;          // +0x40
    const NiCapsuleBV& m_kCapsule;  // +0x48
    float m_fInvRadiusSqr;          // +0x50
    float m_afParameter[3];         // +0x54
};

NiBoxCapsuleIntersector::NiBoxCapsuleIntersector(const NiBoxBV& kBox, const NiCapsuleBV& kCapsule,
    float fMaxTime, float fDerivativeTimeStep, float fPseudodistanceThreshold, int iMaxIterations)
    : NiIntersector(fMaxTime, fDerivativeTimeStep, fPseudodistanceThreshold, iMaxIterations),
      m_kBox(kBox), m_kCapsule(kCapsule)
{
    float fRadius = m_kCapsule.GetRadius();
    m_fInvRadiusSqr = 1.0f / (fRadius * fRadius);
    for (int i = 0; i < 3; i++)
        m_afParameter[i] = FLT_MAX;
}
}   // namespace f4m_141bfde70

// @f4 0x141bfdf00
namespace f4m_141bfdf00 {
// src: PC_PDB_2019 0x141bfdf00 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and local names, layouts)
class NiStream;
class NiTransform;

// src: PDB 1.10.155 (members, constructors, assignment and the operators used here, with their parameters)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    NiPoint3& operator+=(const NiPoint3& pt)
    {
        x += pt.x;
        y += pt.y;
        z += pt.z;
        return *this;
    }

    friend NiPoint3 operator*(float fScalar, const NiPoint3& pt)
    {
        return NiPoint3(fScalar * pt.x, fScalar * pt.y, fScalar * pt.z);
    }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (members)
class NiSegment
{
public:
    NiPoint3 m_kOrigin;
    NiPoint3 m_kDirection;
};

// src: PDB 1.10.155 (members)
class NiCapsule
{
public:
    NiSegment m_kSegment;
    float m_fRadius;
};

// src: PDB 1.10.155 (members)
class NiBox
{
public:
    NiPoint3 m_kCenter;
    NiPoint3 m_akAxis[3];
    float m_afExtent[3];
};

// src: PDB 1.10.155 (the Compute overload used here and its parameters)
class NiSqrDistance
{
public:
    static float Compute(const NiSegment& kSeg, const NiBox& kBox, float& fSegParam, float& fBoxParam0,
                         float& fBoxParam1, float& fBoxParam2);
};
// src: PDB 1.10.155 (virtual slots 0 to 9 and their names)
class NiBoundingVolume
{
public:
    virtual void LoadBinary(NiStream&);
    virtual void SaveBinary(NiStream&);
    virtual ~NiBoundingVolume();
    virtual int Type() const;
    virtual unsigned WhichObjectIntersect() const;
    virtual void UpdateWorldData(const NiBoundingVolume&, const NiTransform&) = 0;
    virtual NiBoundingVolume* Create() const = 0;
    virtual NiBoundingVolume* Clone() const = 0;
    virtual void Copy(const NiBoundingVolume&) = 0;
    virtual bool operator==(const NiBoundingVolume&) const = 0;
};

// src: PDB 1.10.155 (base, members, GetSegment)
class NiCapsuleBV : public NiBoundingVolume
{
public:
    const NiSegment& GetSegment() const { return m_kCapsule.m_kSegment; }

private:
    NiPoint3 m_kCenter;
    NiPoint3 m_kAxis;
    float m_fExtent;
    NiCapsule m_kCapsule;
};

// src: PDB 1.10.155 (base, member, GetBox)
class NiBoxBV : public NiBoundingVolume
{
public:
    const NiBox& GetBox() const { return m_kBox; }

private:
    NiBox m_kBox;
};
// src: PDB 1.10.155 (members, virtual slots 0 to 4 and their names)
class NiIntersector
{
public:
    enum IntersectionType
    {
        IT_INVALID = 0,
        IT_EMPTY = 1,
        IT_CONTACT = 2,
        IT_OVERLAP = 3
    };

    virtual ~NiIntersector();
    virtual void Test(const NiPoint3&, const NiPoint3&);
    virtual void Find(const NiPoint3&, const NiPoint3&);
    virtual float Pseudodistance(const NiPoint3&, const NiPoint3&, float) const = 0;
    virtual void ComputeContactInformation(const NiPoint3&, const NiPoint3&) = 0;

protected:
    float m_fMaxTime;
    float m_fDerivativeTimeStep;
    float m_fInvDerivativeTimeStep;
    float m_fPseudodistanceThreshold;
    int m_iMaxIterations;
    IntersectionType m_eIntersectionType;
    float m_fContactTime;
    NiPoint3 m_kContactPoint;
    NiPoint3 m_kContactNormal;
};

// src: PDB 1.10.155 (base, members, Pseudodistance and its parameters)
class NiBoxCapsuleIntersector : public NiIntersector
{
public:
    virtual float Pseudodistance(const NiPoint3& kV0, const NiPoint3& kV1, float fTime) const;
    virtual void ComputeContactInformation(const NiPoint3& kV0, const NiPoint3& kV1);

private:
    const NiBoxBV& m_kBox;
    const NiCapsuleBV& m_kCapsule;
    float m_fInvRadiusSqr;
    mutable float m_afParameter[3];
};

// The box and the capsule moved on by fTime at kV0 and kV1: the squared distance from the capsule's segment to the
// box, in units of the squared radius, less one (below zero when they overlap). The closest point's box parameters
// are kept.
float NiBoxCapsuleIntersector::Pseudodistance(const NiPoint3& kV0, const NiPoint3& kV1, float fTime) const
{
    NiBox kMBox = m_kBox.GetBox();
    kMBox.m_kCenter += fTime * kV0;
    NiSegment kMSegment = m_kCapsule.GetSegment();
    kMSegment.m_kOrigin += fTime * kV1;

    float fS;
    return NiSqrDistance::Compute(kMSegment, kMBox, fS, m_afParameter[0], m_afParameter[1], m_afParameter[2]) *
               m_fInvRadiusSqr -
           1.0f;
}
}   // namespace f4m_141bfdf00
