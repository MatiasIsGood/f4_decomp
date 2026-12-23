// src/f4staging/f4blk_140510000_3_o2_mnipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "NiPoint4.h"

// @f4 0x1405132c0
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1405132c0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

namespace BSContainer
{
    enum ForEachResult
    {
        FOR_EACH_CONTINUE = 0,
    };
}

// Collision filter info of a body (4 bytes).
class CFilter
{
public:
    unsigned int uiFilter;
};

// Havok hknpBodyId.
struct hknpBodyId
{
    int m_serialAndIndex;
};

// Havok hknpMotionId.
struct hknpMotionId
{
    int m_value;
};

// Havok hknpThreadSafetyCheck.
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

// Holds a read check of the world for its scope.
class hknpReadLock
{
public:
    explicit hknpReadLock(hknpThreadSafetyCheck& arCheck) : rCheck(arCheck) { rCheck.acquireReadAccess(); }
    ~hknpReadLock() { rCheck.releaseReadAccess(); }

    hknpThreadSafetyCheck& rCheck;
};

// Havok hknpBody (0x90 bytes).
class hknpBody
{
public:
    char cData00[0x44];
    CFilter m_collisionFilterInfo;   // 0x44
    char cData48[0x60 - 0x48];
    hknpBodyId m_id;                 // 0x60
    int m_padding64;                 // 0x64
    hknpMotionId m_motionId;         // 0x68
    char cData6C[0x90 - 0x6c];
};

// Havok hknpMotion (0x80 bytes).
class hknpMotion
{
public:
    char cData00[0x20];
    hkHalf m_inverseInertia[4];      // 0x20 (the fourth is the inverse mass)
    char cData28[0x80 - 0x28];
};

// Havok hknpWorld.
class hknpWorld
{
public:
    char cData00[0x20];
    hknpBody* m_bodies;                          // 0x20
    char cData28[0xe0 - 0x28];
    hknpMotion* m_motions;                       // 0xe0
    char cDataE8[0x690 - 0xe8];
    hknpThreadSafetyCheck m_threadSafetyCheck;   // 0x690
};

// The game collision object of a body.
class bhkNPCollisionObject
{
public:
    hknpBodyId GetBodyId() const;
};

namespace TESHavokUtilities
{
    float ScaleGameplayImpulseForce(float afForce, CFilter aFilter, float afMass, bool abFlag);
}

extern float DAT_1459da074;   // fBS2HkScaleSC: game units to Havok units

// hknpBSWorld::applyBodyAngularImpulse
void FUN_141d6d180(hknpWorld* apWorld, hknpBodyId aBodyId, const NiPoint4& arImpulse);

// The body of an id, read under the world's read check.
inline const hknpBody& GetBody(hknpWorld* apWorld, hknpBodyId aBodyId)
{
    const hknpBody* pBody;
    {
        hknpReadLock kLock(apWorld->m_threadSafetyCheck);
        pBody = &apWorld->m_bodies[aBodyId.m_serialAndIndex];
    }
    return *pBody;
}

// The motion of a body, read under the world's read check.
inline const hknpMotion& GetMotion(hknpWorld* apWorld, hknpMotionId aMotionId)
{
    const hknpMotion* pMotion;
    {
        hknpReadLock kLock(apWorld->m_threadSafetyCheck);
        pMotion = &apWorld->m_motions[aMotionId.m_value];
    }
    return *pMotion;
}

// Converts a game-space vector to a Havok-space one (scaled, w = 0).
inline void ToHavokVector(const NiPoint3& arPoint, NiPoint4& arOut)
{
    arOut.v.x = arPoint.x * DAT_1459da074;
    arOut.v.y = arPoint.y * DAT_1459da074;
    arOut.v.z = arPoint.z * DAT_1459da074;
    arOut.v.w = 0.0f;
}

// The closure of an impulse applied to each collision object: direction, force and world.
struct ApplyImpulseClosure
{
    NiPoint3 kDirection;   // 0x00
    float fForce;          // 0x0c
    hknpWorld* pWorld;     // 0x10
};

// A lambda in TESScriptFunctions.cpp, applied to each collision object of a reference: pushes the body with a
// turning impulse along the captured direction, scaled by the body's mass and the captured force.
// src: PC_PDB_2019 0x1405132c0
BSContainer::ForEachResult FUN_1405132c0(ApplyImpulseClosure* apThis, bhkNPCollisionObject* apColObj)
{
    const hknpBody& rBody = GetBody(apThis->pWorld, apColObj->GetBodyId());
    const hknpMotion& rMotion = GetMotion(apThis->pWorld, rBody.m_motionId);
    hkVector4f kInverseInertia;
    kInverseInertia.load<4>(rMotion.m_inverseInertia);
    hkSimdFloat32 kMass;
    kMass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(kInverseInertia.getComponent<3>());
    float fImpulse = TESHavokUtilities::ScaleGameplayImpulseForce(apThis->fForce, rBody.m_collisionFilterInfo, kMass.m_real.m128_f32[0], false);
    NiPoint4 hkimpulse;
    ToHavokVector(fImpulse * apThis->kDirection, hkimpulse);
    FUN_141d6d180(apThis->pWorld, rBody.m_id, hkimpulse);
    return BSContainer::FOR_EACH_CONTINUE;
}
}   // namespace f4m_1405132c0
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
