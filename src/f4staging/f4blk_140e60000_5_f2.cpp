// src/f4staging/f4blk_140e60000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "Actor.h"

// @f4 0x140e65170
namespace f4m_140e65170 {
// A projectile in flight; layout stand-in exposing only the shooter handle at +0x1A8.
class Projectile : public TESObjectREFR
{
public:
    void* unk110;   // 0x110
    void* unk118;   // 0x118
    void* unk120;   // 0x120
    void* unk128;   // 0x128
    void* unk130;   // 0x130
    void* unk138;   // 0x138
    void* unk140;   // 0x140
    void* unk148;   // 0x148
    void* unk150;   // 0x150
    void* unk158;   // 0x158
    void* unk160;   // 0x160
    void* unk168;   // 0x168
    void* unk170;   // 0x170
    void* unk178;   // 0x178
    void* unk180;   // 0x180
    void* unk188;   // 0x188
    void* unk190;   // 0x190
    void* unk198;   // 0x198
    void* unk1a0;   // 0x1a0
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hShooter;   // 0x1a8
};

enum DETECTION_TYPE
{
    DETECTION_TYPE_SOUND = 2
};

class CombatUtilities
{
public:
    static void CalculateClosestProjectileLocation(const Projectile& arProjectile, const NiPoint3& arPoint, float afSpeed, NiPoint3& arLocation);
};

extern BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > DAT_145aa4390;   // player actor handle
extern Actor* DAT_145aa4388;                                                   // player actor
extern float DAT_14371bb70;                                                    // aggro projectile lookahead time

void FUN_140daa8d0(Actor* apThis, Actor& arTarget, DETECTION_TYPE aeType, NiPoint3& arLocation);

// src: PC_PDB_2019 0x140e65170
class lambda_53ba5a99b26e1012ca675fe7277392a1
{
public:
    Actor** ppTarget;     // 0x00
    float* pfRadius;      // 0x08
    bool* pbDetected;     // 0x10

    bool operator()(Projectile* const& aspProjectile) const;
};

// src: PC_PDB_2019 0x140e65170
bool lambda_53ba5a99b26e1012ca675fe7277392a1::operator()(Projectile* const& aspProjectile) const
{
    if (aspProjectile && aspProjectile->hShooter == DAT_145aa4390)
    {
        NiPoint3 projectileLocation;
        CombatUtilities::CalculateClosestProjectileLocation(*aspProjectile, (*ppTarget)->data.Location, DAT_14371bb70, projectileLocation);

        // Q14: 3-axis loop over the point components reproduces the original unrolled squared-distance register allocation.
        const float* pProj = &projectileLocation.x;
        const float* pActor = &(*ppTarget)->data.Location.x;
        float fDistSq = 0.0f;
        for (int i = 0; i < 3; ++i)
        {
            const float fDelta = pProj[i] - pActor[i];
            fDistSq += fDelta * fDelta;
        }

        if (fDistSq < (*pfRadius) * (*pfRadius))
        {
            FUN_140daa8d0(*ppTarget, *DAT_145aa4388, DETECTION_TYPE_SOUND, projectileLocation);
            *pbDetected = true;
        }
    }
    return !*pbDetected;
}
}   // namespace f4m_140e65170
