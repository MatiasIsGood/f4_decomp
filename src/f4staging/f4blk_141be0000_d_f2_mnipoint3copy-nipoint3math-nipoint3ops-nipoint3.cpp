// src/f4staging/f4blk_141be0000_d_f2_mnipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141bed1b0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141bed1b0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

// src: Gamebryo 2.6 source (CoreLibs/NiCollision/NiBoundingVolume.h)
// src: PC_PDB_2019 (NiBoundingVolume)
class NiBoundingVolume
{
public:
    virtual ~NiBoundingVolume();
};

// src: Gamebryo 2.6 source (CoreLibs/NiCollision/NiSegment.h)
// src: PC_PDB_2019 (NiSegment)
class NiSegment
{
public:
    NiPoint3 m_kOrigin;
    NiPoint3 m_kDirection;
};

// src: Gamebryo 2.6 source (CoreLibs/NiCollision/NiCapsule.h)
// src: PC_PDB_2019 (NiCapsule)
class NiCapsule
{
public:
    NiSegment m_kSegment;
    float m_fRadius;
};

// src: Gamebryo 2.6 source (CoreLibs/NiCollision/NiTrigon.h)
// src: PC_PDB_2019 (NiTrigon)
class NiTrigon
{
public:
    NiPoint3 m_kOrigin;
    NiPoint3 m_kEdge0;
    NiPoint3 m_kEdge1;
};

// src: Gamebryo 2.6 source (CoreLibs/NiCollision/NiParallelogram.h)
// src: PC_PDB_2019 (NiParallelogram)
class NiParallelogram
{
public:
    NiPoint3 m_kOrigin;
    NiPoint3 m_kEdge0;
    NiPoint3 m_kEdge1;
};

// src: Gamebryo 2.6 source (CoreLibs/NiCollision/NiSqrDistance.h)
// src: PC_PDB_2019 (NiSqrDistance)
class NiSqrDistance
{
public:
    static float Compute(const NiSegment& kSeg, const NiTrigon& kTri,
        float& fSegParam, float& fTriParam0, float& fTriParam1);
    static float Compute(const NiTrigon& kTri,
        const NiParallelogram& kPgm, float& fTriParam0, float& fTriParam1,
        float& fPgmParam0, float& fPgmParam1);
};

// src: Gamebryo 2.6 source (CoreLibs/NiCollision/NiCapsuleBV.h)
// src: Gamebryo 2.6 source (CoreLibs/NiCollision/NiCapsuleBV.inl)
// src: PC_PDB_2019 (NiCapsuleBV)
class NiCapsuleBV : public NiBoundingVolume
{
public:
    inline const NiPoint3& GetCenter() const
    {
        return m_kCenter;
    }
    inline float GetExtent() const
    {
        return m_fExtent;
    }
    inline float GetRadius() const
    {
        return m_kCapsule.m_fRadius;
    }
    inline const NiSegment& GetSegment() const
    {
        return m_kCapsule.m_kSegment;
    }
    inline const NiPoint3& GetOrigin() const
    {
        return m_kCapsule.m_kSegment.m_kOrigin;
    }
    inline const NiPoint3& GetDirection() const
    {
        return m_kCapsule.m_kSegment.m_kDirection;
    }

    static bool CapsuleTriTestIntersect(float fTime,
        const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiPoint3& kVert0, const NiPoint3& kVert1,
        const NiPoint3& kVert2, const NiPoint3& kV1);

protected:
    NiPoint3 m_kCenter;
    NiPoint3 m_kAxis;
    float m_fExtent;

    NiCapsule m_kCapsule;
};

// src: Gamebryo 2.6 source (NiPoint3.inl, NiPoint3::Dot)
inline float DotAccum(const NiPoint3& kPt0, const NiPoint3& kPt1)
{
    float fResult = kPt0.x * kPt1.x;
    fResult += kPt0.y * kPt1.y;
    fResult += kPt0.z * kPt1.z;
    return fResult;
}

// src: PC_PDB_2019 0x141bed1b0
// src: Gamebryo 2.6 source (CoreLibs/NiCollision/NiCapsuleBV.cpp:181)
bool NiCapsuleBV::CapsuleTriTestIntersect(float fTime,
    const NiBoundingVolume& kABV0, const NiPoint3& kV0,
    const NiPoint3& kVert0, const NiPoint3& kVert1,
    const NiPoint3& kVert2, const NiPoint3& kV1)
{
    const NiCapsuleBV& kCapABV = (const NiCapsuleBV&) kABV0;

    NiTrigon kTri;
    kTri.m_kOrigin = kVert0;
    kTri.m_kEdge0 = kVert1;
    kTri.m_kEdge0 -= kVert0;
    kTri.m_kEdge1 = kVert2;
    kTri.m_kEdge1 -= kVert0;

    NiPoint3 kDeltaV = kV0 - kV1;

    NiPoint3 kTriNormal = kTri.m_kEdge0.Cross(kTri.m_kEdge1) * -1.0f;

    const NiPoint3& kCenter = kCapABV.GetCenter();
    float fNdotC = DotAccum(kTriNormal, kCenter);

    float PseudoRadius = ((kCapABV.GetExtent() > kCapABV.GetRadius()) ?
        (kCapABV.GetExtent()) : (kCapABV.GetRadius()));
    float fNormRadiusSqr = kTriNormal.Dot(kTriNormal) * PseudoRadius
        * PseudoRadius;
    float fNdotT = kTriNormal.Dot(kTri.m_kOrigin);

    float fDistCapTri = fNdotC - fNdotT;
    if (fDistCapTri * fDistCapTri > fNormRadiusSqr)
    {
        NiPoint3 kSurfacePt;
        kTriNormal.Unitize();
        if (fNdotC > fNdotT)
        {
            if (kDeltaV.x * kTriNormal.x + kDeltaV.y * kTriNormal.y + kDeltaV.z * kTriNormal.z >= 0.0f)
                return false;
            NiPoint3 kScaledNormal = -PseudoRadius * kTriNormal;
            kSurfacePt.x = kCapABV.GetCenter().x + kScaledNormal.x;
            kSurfacePt.y = kCapABV.GetCenter().y + kScaledNormal.y;
            kSurfacePt.z = kCapABV.GetCenter().z + kScaledNormal.z;
        }
        else
        {
            if (kDeltaV.x * kTriNormal.x + kDeltaV.y * kTriNormal.y + kDeltaV.z * kTriNormal.z <= 0.0f)
                return false;
            NiPoint3 kScaledNormal = -PseudoRadius * kTriNormal;
            kSurfacePt.x = kCapABV.GetCenter().x + kScaledNormal.x;
            kSurfacePt.y = kCapABV.GetCenter().y + kScaledNormal.y;
            kSurfacePt.z = kCapABV.GetCenter().z + kScaledNormal.z;
        }

        fNdotT = kTriNormal.Dot(kTri.m_kOrigin);
        if (kTriNormal.Dot(kSurfacePt) > fNdotT + 1e-03f)
        {
            if (kTriNormal.Dot(kSurfacePt + fTime * kDeltaV)
                > fNdotT + 1e-03f)
            {
                return false;
            }
        }
    }

    float fSqrDist, fT0, fT1;

    if (kDeltaV != NiPoint3::ZERO)
    {
        NiParallelogram kPgm;
        kPgm.m_kOrigin = kCapABV.GetOrigin();
        kPgm.m_kEdge0 = kCapABV.GetDirection();
        kPgm.m_kEdge1 = fTime * kDeltaV;

        float fP0, fP1;
        fSqrDist = NiSqrDistance::Compute(kTri, kPgm, fT0, fT1, fP0, fP1);
    }
    else
    {
        float fS0;
        fSqrDist = NiSqrDistance::Compute(kCapABV.GetSegment(), kTri, fS0,
            fT0, fT1);
    }

    return fSqrDist <= kCapABV.GetRadius() * kCapABV.GetRadius();
}
}   // namespace f4m_141bed1b0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
