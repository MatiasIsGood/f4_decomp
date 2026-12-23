// src/f4staging/f4blk_141d80000_0_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141d807d0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141d807d0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpMotionId
{
    int m_value;
};

struct hknpMotion
{
    hkVector4f m_centerOfMass;
    unsigned char pad10[0x70];
};

class hknpBody
{
public:
    unsigned char pad00[0x68];
    hknpMotionId m_motionId;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpWorld
{
public:
    unsigned char pad00[0xe0];
    hknpMotion* m_motions;
    unsigned char padE8[0x5a8];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    struct ReadGuard
    {
        hknpThreadSafetyCheck* check;
        ReadGuard(hknpThreadSafetyCheck* c) : check(c) { check->acquireReadAccess(); }
        ~ReadGuard() { check->releaseReadAccess(); }
    };

    const hknpMotion& getMotion(hknpMotionId aMotionId) const
    {
        ReadGuard g(&m_threadSafetyCheck);
        return m_motions[aMotionId.m_value];
    }
};

class hknpBSWorld : public hknpWorld
{
};

class bhkPhysicsSystem
{
public:
    const hknpBSWorld* getWorld() const;
};

class bhkNPCollisionObject
{
public:
    unsigned char pad00[0x20];
    bhkPhysicsSystem* spSystem;

    const hknpBody* GetBody() const;
    bool GetCenterOfMassInWorld(hkVector4f& arCenterOfMass) const;
};

// src: PC_PDB_2019 0x141d807d0
bool bhkNPCollisionObject::GetCenterOfMassInWorld(hkVector4f& arCenterOfMass) const
{
    bool bResult = false;
    if (spSystem->getWorld())
    {
        bhkPhysicsSystem* pSystem = spSystem;
        const hknpMotion& motion = pSystem->getWorld()->getMotion(GetBody()->m_motionId);
        arCenterOfMass = motion.m_centerOfMass;
        bResult = true;
    }
    return bResult;
}
}   // namespace f4m_141d807d0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
