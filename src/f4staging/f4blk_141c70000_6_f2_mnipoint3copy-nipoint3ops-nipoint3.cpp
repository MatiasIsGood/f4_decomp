// src/f4staging/f4blk_141c70000_6_f2_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "NiTransform.h"

// @f4 0x141c76030
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141c76030 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class NiColorA;
class NiAVObject;
class NiPSysSpawnModifier;
class NiPSysColliderManager;

class NiParticleInfo {
public:
    const NiPoint3& QVelocity() const { return m_kVelocity; }
    void SetVelocity(const NiPoint3& value) { m_kVelocity = value; }
    NiPoint3 m_kVelocity;
    float m_fAge, m_fLifeSpan, m_fLastUpdate;
    unsigned short m_usCode;
    unsigned char particleState[6];
};
class NiPSysData {
public:
    unsigned char particlesData[0x90];
    NiParticleInfo* m_pkParticleInfo;
};
class NiPSysCollider : public NiRefObject {
public:
    float m_fBounce;
    bool m_bSpawnOnCollide, m_bDieOnCollide;
    NiPSysSpawnModifier* m_pkSpawnModifier;
    NiPoint3 m_kCollisionPoint;
    float m_fCollisionTime;
    NiPSysColliderManager* m_pkManager;
    NiPSysCollider* m_spNext;

    virtual void Update(float, NiPSysData*, unsigned short, NiPoint3*, NiPoint3*, NiColorA*);
};
class NiPlane {
public:
    NiPoint3 m_kNormal;
    float m_fConstant;
};
class NiPSysPlanarCollider : public NiPSysCollider {
public:
    NiAVObject* m_pkColliderObj;
    float m_fWidth, m_fHeight;
    NiPoint3 m_kXAxis, m_kYAxis;
    float m_fHalfSqScaledWidth, m_fHalfSqScaledHeight;
    NiPlane m_kPlane;
    NiPoint3 m_kPosition;
    NiMatrix3 m_kRotation;
    NiTransform m_kLastColliderTransform, m_kLastPSysTransform;

    virtual void Update(float, NiPSysData*, unsigned short, NiPoint3*, NiPoint3*, NiColorA*);
};

// src: PC_PDB_2019 0x141c76030
void NiPSysPlanarCollider::Update(float fTime, NiPSysData* pkData, unsigned short usCurParticle,
                                  NiPoint3* apVerts, NiPoint3* apNormals, NiColorA* apColors)
{
    NiParticleInfo& particle = pkData->m_pkParticleInfo[usCurParticle];
    const NiPoint3& incoming = particle.QVelocity();
    NiPoint3 correction = m_kPlane.m_kNormal;
    float normalSpeed = incoming.Dot(correction);
    correction *= -normalSpeed;
    if (fTime == m_fCollisionTime && normalSpeed < 0.001f) {
        particle.SetVelocity(incoming + correction);
    } else {
        correction *= 2.0f;
        particle.SetVelocity(incoming + correction);
        particle.SetVelocity(particle.QVelocity() * m_fBounce);
    }
    NiPSysCollider::Update(fTime, pkData, usCurParticle, apVerts, apNormals, apColors);
}
}   // namespace f4m_141c76030
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
