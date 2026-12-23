// src/f4staging/f4blk_141c70000_a_o2_mnipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x141c7a330
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141c7a330 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class NiAVObject;
class NiColorA;

// src: PC_PDB_2019 (class NiParticleInfo, 32 bytes); only what is used here is declared
// Stands for the engine's member-wise NiPoint3::operator= (kept copy 0x1400079e0), which the shared NiPoint3.h does not
// declare; 'a = b' with the header's trivial copy merges the stores and gives different bytes.
inline void AssignMemberwise(NiPoint3& arDst, const NiPoint3& arSrc)
{
    arDst.x = arSrc.x;
    arDst.y = arSrc.y;
    arDst.z = arSrc.z;
}

class NiParticleInfo
{
public:
    NiPoint3 m_kVelocity;   // 00
    char cPad0C[0x20 - 0x0C];
};

// src: PC_PDB_2019 (class NiPSysData, 176 bytes); only what is used here is declared
class NiPSysData
{
public:
    NiParticleInfo* GetParticleInfo() { return m_pkParticleInfo; }

    char cPad00[0x90];
    NiParticleInfo* m_pkParticleInfo;   // 90
};

// src: PC_PDB_2019 (class NiPSysCollider); only what is used here is declared
class NiPSysCollider : public NiRefObject
{
public:
    virtual void Update(float fTime, NiPSysData* pkData, unsigned short usCurParticle, NiPoint3* apVerts, NiPoint3* apNormals, NiColorA* apColors);

    float m_fBounce;               // 10
    char cPad14[0x20 - 0x14];
    NiPoint3 m_kCollisionPoint;    // 20
    char cPad2C[0x40 - 0x2C];
};

// src: PC_PDB_2019 (class NiPSysSphericalCollider, 224 bytes); only what is used here is declared
class NiPSysSphericalCollider : public NiPSysCollider
{
public:
    virtual void Update(float fTime, NiPSysData* pkData, unsigned short usCurParticle, NiPoint3* apVerts, NiPoint3* apNormals, NiColorA* apColors);

    NiAVObject* m_pkColliderObj;   // 40
    float m_fRadius;               // 48
    float m_fScaledRadius;         // 4C
    float m_fRadiusSq;             // 50
    NiPoint3 m_kPosition;          // 54
};

// src: PC_PDB_2019 0x141c7a330
void NiPSysSphericalCollider::Update(float fTime, NiPSysData* pkData, unsigned short usCurParticle, NiPoint3* apVerts, NiPoint3* apNormals, NiColorA* apColors)
{
    NiParticleInfo* pkCurrentParticle = &pkData->GetParticleInfo()[usCurParticle];
    NiPoint3 kNormal = m_kCollisionPoint - m_kPosition;
    kNormal *= 1.0f / m_fScaledRadius;
    float fDot = pkCurrentParticle->m_kVelocity.x * kNormal.x + pkCurrentParticle->m_kVelocity.y * kNormal.y + pkCurrentParticle->m_kVelocity.z * kNormal.z;
    kNormal *= -fDot;
    AssignMemberwise(pkCurrentParticle->m_kVelocity, pkCurrentParticle->m_kVelocity + kNormal);
    AssignMemberwise(pkCurrentParticle->m_kVelocity, pkCurrentParticle->m_kVelocity + kNormal);
    AssignMemberwise(pkCurrentParticle->m_kVelocity, pkCurrentParticle->m_kVelocity * m_fBounce);

    NiPSysCollider::Update(fTime, pkData, usCurParticle, apVerts, apNormals, apColors);
}
}   // namespace f4m_141c7a330
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
