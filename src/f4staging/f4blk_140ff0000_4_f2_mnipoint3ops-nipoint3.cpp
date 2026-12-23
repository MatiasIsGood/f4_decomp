// src/f4staging/f4blk_140ff0000_4_f2_mnipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x140ff4960
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140ff4960 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class CombatAimControllerStub
{
public:
    void* vtable;
    uint64_t refCount;
    void* pCombatController;
    NiPoint3 AimLocation;
    uint32_t hTarget;
    int32_t ePriority;
    int32_t eCurrentPriority;
    uint32_t uiOwnerID;
    int32_t Flags;
    float timerStart;
    float timerTarget;
};

class CombatProjectileAimController : public CombatAimControllerStub
{
public:
    void* pProjectile;
    float fProjectileSpeed;
    float fProjectileRadius;
    float fProjectileDelay;
    NiPoint3 AnticipatedLocation;
    NiPoint3 AnticipatedRotation;
    NiPoint2 AnticipatedAimAngles;
    NiPoint3 AnticipatedFireLocation;
    NiPoint3 TargetLocation;
    NiPoint3 TargetLocationOffset;
    NiPoint3 AimOffset;
    float fImpactTime;
    float fFireTime;
    float fMinRange;
    float fMaxRange;
    float fAimVariance;
    void* spFireNode;

    void FUN_140ff4960(Actor* apActor, const NiPoint3& arActorLocation,
                       const NiPoint3& arActorRotation, const NiPoint2& arAimAngles,
                       NiPoint3& arFireLocation) const;
};

float FUN_140db6ec0(const Actor*);
NiPoint3& FUN_1410b7830(float, NiPoint3&);
float FUN_140d86660(const Actor*) throw();
float FUN_140db7010(const Actor*);
float FUN_140ca6970(const NiPoint3*, const NiPoint2*);
void FUN_141c94530(NiPoint3*, float, unsigned int);
void* FUN_140db8e40(void*, void*);
bool FUN_140ff3070(Actor*, uint32_t, void*, const NiPoint2*, NiPoint3*);
void FUN_140ca67a0(const NiPoint3*, NiPoint3*);

void CombatProjectileAimController::FUN_140ff4960(
    Actor* apActor, const NiPoint3& arActorLocation,
    const NiPoint3& arActorRotation, const NiPoint2& arAimAngles,
    NiPoint3& arFireLocation) const
{
    void* fireNode = spFireNode;
    if (fireNode != 0 &&
        ((((uint32_t)*(const uint32_t*)((const uint8_t*)apActor + 0x134) >> 14) & 0xfU) - 5U) <= 3U)
    {
        NiPoint3 offsetVector;
        offsetVector.x = *(float*)((uint8_t*)fireNode + 0xa0) - *(const float*)((const uint8_t*)apActor + 0xd0);
        offsetVector.y = *(float*)((uint8_t*)fireNode + 0xa4) - *(const float*)((const uint8_t*)apActor + 0xd4);
        offsetVector.z = *(float*)((uint8_t*)fireNode + 0xa8) - *(const float*)((const uint8_t*)apActor + 0xd8);

        float heading = FUN_140db6ec0(apActor);
        NiPoint3 headingVector;
        FUN_1410b7830(heading, headingVector);

        float dot = headingVector * offsetVector;

        float limit = FUN_140d86660(apActor);

        if (dot < limit)
        {
            arFireLocation = offsetVector;
        }
        else
        {
            dot = dot - limit;
            NiPoint3 corrected = offsetVector - headingVector * dot;
            arFireLocation.y = corrected.y;
            arFireLocation.z = corrected.z;
            (&arFireLocation.x)[0] = corrected.x;

            float aimLooking = FUN_140db7010(apActor);
            arFireLocation.z = tanf(aimLooking) * dot + arFireLocation.z;
        }

        float aimHeading = FUN_140ca6970(&arActorRotation, &arAimAngles);
        float headingDiff = heading - aimHeading;
        FUN_141c94530(&arFireLocation, headingDiff, 2);

        arFireLocation.x = arActorLocation.x + arFireLocation.x;
        arFireLocation.y = arActorLocation.y + arFireLocation.y;
        arFireLocation.z = arActorLocation.z + arFireLocation.z;
    }
    else
    {
        uint32_t equipIndex = *(const uint8_t*)((const uint8_t*)this + 0x30);
        uint64_t stanceStorage;
        void* stance = FUN_140db8e40(apActor, &stanceStorage);
        FUN_140ff3070(apActor, equipIndex, stance, &arAimAngles, &arFireLocation);
        FUN_140ca67a0(&arActorRotation, &arFireLocation);

        arFireLocation.x = arActorLocation.x + arFireLocation.x;
        arFireLocation.y = arActorLocation.y + arFireLocation.y;
        arFireLocation.z = arActorLocation.z + arFireLocation.z;
    }
}
}   // namespace f4m_140ff4960
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
