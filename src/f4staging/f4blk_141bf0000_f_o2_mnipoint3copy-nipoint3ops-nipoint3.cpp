// src/f4staging/f4blk_141bf0000_f_o2_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141bff290
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141bff290 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: Gamebryo 2.6 source (CoreLibs/NiCollision/NiTrigon.h)
// src: PC_PDB_2019 (NiTrigon)
class NiTrigon
{
public:
    NiPoint3 GetNormal() const;

    NiPoint3 m_kOrigin;
    NiPoint3 m_kEdge0;
    NiPoint3 m_kEdge1;
};

// src: Gamebryo 2.6 source (CoreLibs/NiCollision/NiIntersector.h)
// src: PC_PDB_2019 (NiIntersector)
class NiIntersector
{
public:
    enum IntersectionType
    {
        IT_INVALID,
        IT_EMPTY,
        IT_CONTACT,
        IT_OVERLAP
    };

    virtual ~NiIntersector();
    virtual void Test(const NiPoint3& kV0, const NiPoint3& kV1);
    virtual void Find(const NiPoint3& kV0, const NiPoint3& kV1);

protected:
    virtual float Pseudodistance(const NiPoint3& kV0, const NiPoint3& kV1, float fTime) const = 0;
    virtual void ComputeContactInformation(const NiPoint3& kV0, const NiPoint3& kV1) = 0;

    float m_fMaxTime;
    float m_fDerivativeTimeStep, m_fInvDerivativeTimeStep;
    float m_fPseudodistanceThreshold;
    int m_iMaxIterations;
    IntersectionType m_eIntersectionType;
    float m_fContactTime;
    NiPoint3 m_kContactPoint, m_kContactNormal;
};

class NiCapsuleBV;

// src: Gamebryo 2.6 source (CoreLibs/NiCollision/NiCapsuleTriIntersector.h)
// src: PC_PDB_2019 (NiCapsuleTriIntersector)
class NiCapsuleTriIntersector : public NiIntersector
{
private:
    virtual float Pseudodistance(const NiPoint3& kV0, const NiPoint3& kV1, float fTime) const;
    virtual void ComputeContactInformation(const NiPoint3& kV0, const NiPoint3& kV1);

    const NiCapsuleBV& m_kCapsule;
    NiTrigon m_kTri;
    float m_fInvRadiusSqr;
    mutable float m_fParameter0, m_fParameter1;
};

// src: PC_PDB_2019 0x141bff290
// src: Gamebryo 2.6 source (CoreLibs/NiCollision/NiCapsuleTriIntersector.cpp:51)
void NiCapsuleTriIntersector::ComputeContactInformation(const NiPoint3&, const NiPoint3& kV1)
{
    NiPoint3 kScaledEdge1 = m_kTri.m_kEdge1;
    kScaledEdge1 *= m_fParameter1;
    m_kContactPoint = m_kTri.m_kEdge0;
    m_kContactPoint *= m_fParameter0;
    m_kContactPoint += kScaledEdge1;
    m_kContactPoint += m_kTri.m_kOrigin;

    m_kContactNormal = m_kTri.GetNormal();
    m_kContactNormal *= -1.0f;

    if (m_eIntersectionType == IT_CONTACT)
        m_kContactPoint += m_fContactTime * kV1;
}
}   // namespace f4m_141bff290
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
