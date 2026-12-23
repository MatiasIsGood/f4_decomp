// src/f4staging/f4blk_141d90000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141d90130
namespace f4m_141d90130 {
struct hknpBodyId
{
    int m_value;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpReadAccess
{
public:
    explicit hknpReadAccess(hknpThreadSafetyCheck& check) : m_check(check)
    {
        m_check.acquireReadAccess();
    }

    ~hknpReadAccess()
    {
        m_check.releaseReadAccess();
    }

private:
    hknpThreadSafetyCheck& m_check;
};

struct hknpBody
{
    unsigned char pad00[0x60];
    hknpBodyId m_id;
    unsigned char pad64[4];
    int m_motionId;
    unsigned char pad6C[0x24];
};

struct hknpMotion
{
    hkVector4f m_centerOfMass;
    unsigned char pad10[0x10];
    hkHalf m_inverseInertiaAndMass[4];
    hknpBodyId m_firstAttachedBodyId;
    unsigned char pad2C[0x54];

    hkSimdFloat32 getMass() const
    {
        hkVector4f inverseInertiaAndMass;
        inverseInertiaAndMass.load<4, HK_IO_NATIVE_ALIGNED>(m_inverseInertiaAndMass);
        const hkSimdFloat32 invMass = inverseInertiaAndMass.getComponent<3>();
        hkSimdFloat32 mass;
        mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(invMass);
        return mass;
    }
};

class hknpBSWorld
{
public:
    const hknpBody& getBody(hknpBodyId id)
    {
        hknpReadAccess access(m_threadSafetyCheck);
        return m_bodies[id.m_value];
    }

    const hknpMotion& getMotion(int id)
    {
        hknpReadAccess access(m_threadSafetyCheck);
        return m_motions[id];
    }

private:
    unsigned char pad00[0x20];
    hknpBody* m_bodies;
    unsigned char pad28[0xB8];
    hknpMotion* m_motions;
    unsigned char padE8[0x5A8];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

class bhkNPCollisionObject
{
public:
    hknpBodyId GetBodyId() const;
    bool IsTrigger() const;
};

extern "C" hknpBSWorld* FUN_141d7f860(bhkNPCollisionObject*);

struct lambda_b4a1bce699ae2103dfbf5a0517b8dc94
{
    float& totalMass;
    hkVector4f& centerOfMass;

    int operator()(bhkNPCollisionObject* apColObj) const;
};

// src: PC_PDB_2019 0x141d90130
int lambda_b4a1bce699ae2103dfbf5a0517b8dc94::operator()(bhkNPCollisionObject* apColObj) const
{
    hknpBSWorld* world = FUN_141d7f860(apColObj);
    if (world && !apColObj->IsTrigger()) {
        const hknpBody& body = world->getBody(apColObj->GetBodyId());
        const hknpMotion& motion = world->getMotion(body.m_motionId);
        if (motion.m_firstAttachedBodyId.m_value == body.m_id.m_value) {
            const hkSimdFloat32 mass = motion.getMass();
            const hkReal fMass = mass.getReal();
            const hkVector4f motionCenter = motion.m_centerOfMass;
            const hkReal fTotal = fMass + totalMass;
            totalMass = fTotal;
            hkReal fFraction = 0.0f;
            if (fTotal != 0.0f)
                fFraction = fMass / fTotal;
            const hkSimdFloat32 weightS(fFraction);
            const __m128 weight = weightS.m_real;
            const __m128 currentCenter = centerOfMass.m_quad;
            const __m128 delta = _mm_sub_ps(motionCenter.m_quad, currentCenter);
            centerOfMass.m_quad = _mm_add_ps(_mm_mul_ps(delta, weight), currentCenter);
        }
    }
    return 0;
}
}   // namespace f4m_141d90130
