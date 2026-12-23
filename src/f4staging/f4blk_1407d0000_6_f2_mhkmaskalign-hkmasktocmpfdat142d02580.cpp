// src/f4staging/f4blk_1407d0000_6_f2_mhkmaskalign-hkmasktocmpfdat142d02580.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F DAT_142d02580
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x1407d69d0
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_1407d69d0 {
// src: PC_PDB_2019 0x1407d69d0
#define HK_MASKTOCMP_F DAT_142d02580
#define HKMASKALIGN_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1407d69d0
struct hknpBodyIdBaseDiscriminant {};

// src: PC_PDB_2019 0x1407d69d0
struct hknpBodyId : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
    __forceinline hknpBodyId() {}
    explicit __forceinline hknpBodyId(unsigned int v) : hkHandle(static_cast<int>(v)) {}
};

// src: PC_PDB_2019 0x1414b2500
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

// src: PC_PDB_2019 0x1407d69d0
struct hknpBody
{
    hkTransformf m_transform;   // +0x00 (m_translation at +0x30)
    uint32_t m_pad40;           // +0x40
    uint32_t m_flags;           // +0x44
    uint8_t m_pad48[0x20];      // +0x48
    int m_motionId;             // +0x68
    uint8_t m_pad6C[0x24];      // +0x6C
};

// src: PC_PDB_2019 0x1407d69d0
struct hknpMotion
{
    uint8_t m_pad00[0x20];                // +0x00
    hkHalf m_inverseInertiaAndMass[4];    // +0x20
    uint8_t m_pad28[0x58];                // +0x28

    __forceinline float getMass() const
    {
        hkVector4f invInertiaAndMass;
        invInertiaAndMass.load<4>(m_inverseInertiaAndMass);
        hkSimdFloat32 invMass = invInertiaAndMass.getComponent<3>();
        hkSimdFloat32 mass;
        mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(invMass);
        return mass.getReal();
    }
};

// src: PC_PDB_2019 0x1407d69d0
class hknpWorld
{
public:
    uint8_t m_pad00[0x20];                            // +0x00
    hknpBody* m_bodies;                               // +0x20
    uint8_t m_pad28[0xB8];                            // +0x28
    hknpMotion* m_motions;                            // +0xE0
    uint8_t m_padE8[0x5A8];                           // +0xE8
    mutable hknpThreadSafetyCheck m_threadSafetyCheck; // +0x690

    __forceinline const hknpBody& getBody(hknpBodyId id) const
    {
        m_threadSafetyCheck.acquireReadAccess();
        const hknpBody& body = m_bodies[static_cast<int>(id.value())];
        m_threadSafetyCheck.releaseReadAccess();
        return body;
    }

    __forceinline const hknpMotion& getMotion(int motionId) const
    {
        m_threadSafetyCheck.acquireReadAccess();
        const hknpMotion& motion = m_motions[motionId];
        m_threadSafetyCheck.releaseReadAccess();
        return motion;
    }

    __forceinline const hkVector4f& getBodyPosition(hknpBodyId id) const
    {
        m_threadSafetyCheck.acquireReadAccess();
        const hknpBody& body = getBody(id);
        m_threadSafetyCheck.releaseReadAccess();
        return body.m_transform.getTranslation();
    }

    // src: PC_PDB_2019 0x1414b3570
    const hkVector4f& getBodyLinearVelocity(hknpBodyId id) const;
};

// src: PC_PDB_2019 0x1407d69d0
class hknpBSWorld : public hknpWorld
{
};

// src: PC_PDB_2019 0x1400f9fe0
class TES
{
public:
    uint8_t m_pad00[0x58];
    void* pInteriorCell;

    bool GetLandHeight(const NiPoint3& arPoint, float& afHeight);
};

// src: PC_PDB_2019 0x145aa4288
extern TES* DAT_145aa4288;

// src: PC_PDB_2019 0x140d5bbb0
class TaskQueueInterface
{
public:
    void QueueWaterSplashEffects(float afSplashForce, const NiPoint3& arLocation);
    void QueueAddRipple(float afSize, const NiPoint3& arLocation);
};

extern TaskQueueInterface* DAT_145ac64f0;
extern float DAT_145a57a38;
extern const float DAT_14374a108;
extern float DAT_14372b520;
extern float DAT_14372b538;
extern float DAT_14372b508;

// src: PC_PDB_2019 0x1407d69d0
namespace bhkUtilFunctions
{
    __forceinline float HkToBS(float afValue)
    {
        return afValue * DAT_14374a108;
    }
}

// src: PC_PDB_2019 0x1407d69d0
namespace BGSWaterCollisionManager
{
    void PlaySplashEffects(hknpBodyId aBodyId, hknpBSWorld* apPhysicsWorld, float afWaterHeight)
    {
        if (!aBodyId.isValid() || DAT_145a57a38 > 0.0f)
        {
            return;
        }

        const hknpBody& body = apPhysicsWorld->getBody(aBodyId);
        if ((body.m_flags & 0x7F) == 8)
        {
            return;
        }

        const hknpMotion& motion = apPhysicsWorld->getMotion(body.m_motionId);
        float mass = motion.getMass();

        const hkVector4f& linearVel = apPhysicsWorld->getBodyLinearVelocity(aBodyId);
        float zVel = bhkUtilFunctions::HkToBS(linearVel.getComponent(2).getReal());
        float absZVel = fabsf(zVel);
        if (absZVel < 0.001f)
        {
            return;
        }

        float splashForce = absZVel * DAT_14372b520 + mass;
        if (zVel > 0.0f)
        {
            splashForce *= DAT_14372b538;
        }

        const hkVector4f& pos = apPhysicsWorld->getBodyPosition(aBodyId);
        NiPoint3 location;
        location.x = bhkUtilFunctions::HkToBS(pos.getComponent(0).getReal());
        location.y = bhkUtilFunctions::HkToBS(pos.getComponent(1).getReal());
        location.z = bhkUtilFunctions::HkToBS(pos.getComponent(2).getReal());

        float flandHeight = afWaterHeight;
        if (!DAT_145aa4288->pInteriorCell && DAT_145aa4288->GetLandHeight(location, flandHeight) && flandHeight > afWaterHeight)
        {
            return;
        }

        location.z = afWaterHeight;
        DAT_145ac64f0->QueueWaterSplashEffects(splashForce, location);
        DAT_145ac64f0->QueueAddRipple(0.01f, location);
        DAT_145a57a38 = DAT_14372b508;
    }
}
}   // namespace f4m_1407d69d0
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_MASKTOCMP_F")
