// src/f4staging/f4blk_141c70000_a_f2_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <math.h>

// @f4 0x141c7a0a0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141c7a0a0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class NiParticleInfo {
  public:
    NiPoint3 m_kVelocity;
    float m_fAge, m_fLifeSpan, m_fLastUpdate;
    unsigned short m_usGeneration, m_usCode;
    short sSubTexFrame;
    unsigned short sSubTexFrameCount;
};

class NiPSysData {
  public:
    char particlesData[0x90];
    NiParticleInfo* m_pkParticleInfo;
};

class NiPSysSpawnModifier;
class NiPSysColliderManager;
class NiAVObject;

class NiPSysCollider : public NiRefObject {
  public:
    virtual NiPSysCollider* Resolve(float fInitialTime, float& fCollisionTime, NiPSysData* pkData,
                                    unsigned short usCurParticle, const NiPoint3& arPosition);
    float m_fBounce;
    bool m_bSpawnOnCollide, m_bDieOnCollide;
    NiPSysSpawnModifier* m_pkSpawnModifier;
    NiPoint3 m_kCollisionPoint;
    float m_fCollisionTime;
    NiPSysColliderManager* m_pkManager;
    NiPSysCollider* m_spNext; // The next collider occupies one pointer slot before the sphere data.
};

class NiPSysSphericalCollider : public NiPSysCollider {
  public:
    virtual NiPSysCollider* Resolve(float fInitialTime, float& fCollisionTime, NiPSysData* pkData,
                                    unsigned short usCurParticle, const NiPoint3& arPosition);
    NiAVObject* m_pkColliderObj;
    float m_fRadius, m_fScaledRadius, m_fRadiusSq;
    NiPoint3 m_kPosition;
};

// src: PC_PDB_2019 0x141c7a0a0
NiPSysCollider* NiPSysSphericalCollider::Resolve(float fInitialTime, float& fCollisionTime,
                                                 NiPSysData* pkData, unsigned short usCurParticle,
                                                 const NiPoint3& arPosition) {
    const NiPoint3& velocity = pkData->m_pkParticleInfo[usCurParticle].m_kVelocity;
    bool hit = false;
    NiPoint3 delta(arPosition);
    delta -= m_kPosition;
    float radiusSquared = m_fRadiusSq;
    float radialDifference = delta.Dot(delta) - radiusSquared;
    bool inside = -radialDifference > 0.001f;
    if (inside || radialDifference > 0.001f) {
        float travelTime = -velocity.Dot(delta);
        if (inside || travelTime > 0.0f) {
            float speedSquared = velocity.Dot(velocity);

            travelTime /= speedSquared;
            NiPoint3 nearest = velocity;
            nearest *= travelTime;
            nearest += arPosition;
            nearest -= m_kPosition;
            float missSquared = nearest.Dot(nearest);
            if (inside || missSquared < radiusSquared) {
                float signedHalfChordSq = radiusSquared - missSquared;
                if (missSquared < radiusSquared)
                    travelTime += sqrtf(signedHalfChordSq / speedSquared);
                else
                    travelTime -= sqrtf(-signedHalfChordSq / speedSquared);
                if (travelTime < fCollisionTime - fInitialTime) {
                    fCollisionTime = fInitialTime + travelTime;
                    m_fCollisionTime = fCollisionTime;
                    m_kCollisionPoint = velocity;
                    m_kCollisionPoint *= travelTime;
                    m_kCollisionPoint += arPosition;
                    hit = true;
                }
            }
        }
    }
    NiPSysCollider* next =
        NiPSysCollider::Resolve(fInitialTime, fCollisionTime, pkData, usCurParticle, arPosition);
    if (next)
        return next;
    return hit ? this : 0;
}
}   // namespace f4m_141c7a0a0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
