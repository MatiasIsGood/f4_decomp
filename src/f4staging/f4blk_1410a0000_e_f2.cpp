// src/f4staging/f4blk_1410a0000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include "NiPoint3.h"

// @f4 0x1410aebd0
namespace f4m_1410aebd0 {
struct Actor;
struct CombatController;

// The Actor vtable, of which only the heading accessor is used: it sits at 0x638. // src: reasoned
struct ActorVtbl
{
    char pad000[0x638];
    float (*GetHeading)(Actor* apSelf);
};

// Only the part of Actor this function reads. // src: PDB 1.10.155
struct Actor
{
    ActorVtbl* vtbl;                        // 0x000
    char pad008[0xc8];                      // 0x008
    __m128 location;                        // 0x0d0  position in the world, the first REFR_DATA field
    char pad0e0[0x248];                     // 0x0e0
    CombatController* pCombatController;    // 0x328
};

extern const float DAT_142c48d60;   // 1.0f
extern const float DAT_142c49dd8;   // pi
extern const float DAT_142c49ddc;   // -pi
extern const float DAT_142c4b190;   // 1.0e-6f
extern float DAT_1437cd118;         // two pi

struct CombatUtilities
{
    static float GetAngleToTarget(Actor* apAttacker, Actor* apTarget, float& afDeltaX);
};

// Angle from the attacker's heading to the target's position, wrapped into -pi..pi. // src: PC_PDB_2019 0x1410aebd0
float CombatUtilities::GetAngleToTarget(Actor* apAttacker, Actor* apTarget, float& afDeltaX)
{
    afDeltaX = 0.0f;
    if (apAttacker == nullptr || apTarget == nullptr || apAttacker->pCombatController == nullptr)
        return 0.0f;

    // The heading of the line of sight, with the position read as the 16-byte value it is stored as.
    __m128 vDelta = _mm_sub_ps(apTarget->location, apAttacker->location);
    float dx = vDelta.m128_f32[0];
    float dy = vDelta.m128_f32[1];
    float dz = vDelta.m128_f32[2];
    float dy2 = dy * dy;
    float dz2 = dz * dz;
    float dx2 = dx * dx;
    float fLength = sqrtf(dy2 + dx2 + dz2);

    NiPoint3 movedir;
    if (fLength > DAT_142c4b190)
    {
        float fInvLength = DAT_142c48d60 / fLength;
        movedir.x = dx * fInvLength;
        movedir.y = dy * fInvLength;
        movedir.z = dz * fInvLength;
    }
    else
    {
        movedir.x = 0.0f;
        movedir.y = 0.0f;
        movedir.z = 0.0f;
    }

    float fAngleDelta = movedir.GetUnclampedZAngleFromVector() - apAttacker->vtbl->GetHeading(apAttacker);
    if (fAngleDelta == 0.0f)
        return fAngleDelta;
    if (fAngleDelta < 0.0f)
    {
        if (fAngleDelta <= DAT_142c49ddc)
            fAngleDelta += DAT_1437cd118;
    }
    else if (fAngleDelta > DAT_142c49dd8)
    {
        fAngleDelta = DAT_1437cd118 - fAngleDelta;
    }
    return fAngleDelta;
}
}   // namespace f4m_1410aebd0
