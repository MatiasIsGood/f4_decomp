// src/f4staging/f4blk_140fb0000_8_f5_mbstarray-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "NiMatrix3.h"
#include "NiPoint3.h"
#include "TESObjectREFR.h"
#include <new>
#include <math.h>
#include <stddef.h>
#include <stdint.h>

// @f4 0x140fb8880
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140fb8880 {
// The function-local static of this function, written out as the compiler generates it
// (guard bit and construction), because only placeholder storage binds here.

#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class BGSProjectile;
class MagicCaster;

// The data handed to a projectile at launch: where it starts and the normal
// it was launched against.
// src: PDB 1.10.155 (class, the origin and contact normal members; flat, the rest as one gap)
class ProjectileLaunchData
{
public:
    NiPoint3 Origin;          // 0x00
    NiPoint3 ContactNormal;   // 0x0c
    unsigned char unknown018[0x88];   // 0x18
};

// The projectile form's data block, at 0xc0 in BGSProjectile.
// src: PDB 1.10.155 (struct, the layout up to the explosion proximity)
struct BGSProjectileData
{
    uint32_t flags;                // 0x00
    float gravity;                 // 0x04
    float speed;                   // 0x08
    float range;                   // 0x0c
    void* light;                   // 0x10
    void* muzzleFlashLight;        // 0x18
    float explosionProximity;      // 0x20
};

// src: PDB 1.10.155 (class, the nested flag enumeration, the flag test, the data member; flat otherwise)
class BGSProjectile
{
public:
    virtual ~BGSProjectile();

    enum BGSProjectileFlags
    {
        HITSCAN = 1,
        EXPLOSION = 2,
        EXPLOSION_ALT_TRIGGER = 4,
        MUZZLE_FlASH = 8,
        BOUNCE_ON_IMPACT = 0x10,
        CAN_TURN_OFF = 0x20,
        CAN_PICKUP = 0x40,
        SUPERSONIC = 0x80,
        PINS_LIMBS = 0x100,
        PASS_SM_TRANSPARENT = 0x200,
        DISABLE_COMBAT_AIM_CORRECTION = 0x400,
        PENETRATES_GEOMETRY = 0x800,
        CONTINUOUS_UPDATE = 0x1000,
        SEEKS_TARGET = 0x2000,
        FIRST_MOTION_BIT = 0x10,
        MOTION_MISSILE = 0x10000,
        MOTION_GRENADE = 0x20000,
        MOTION_BEAM = 0x40000,
        MOTION_FLAMETHROWER = 0x80000,
        MOTION_CONE = 0x100000,
        MOTION_BARRIER = 0x200000,
        MOTION_ARROW = 0x400000,
        MOTIONTYPES = 0x7f0000,
    };

    bool IsFlagSet(BGSProjectileFlags aeFlag) const { return (Data.flags & aeFlag) != 0; }

    unsigned char unknown008[0xb8];
    BGSProjectileData Data;        // 0xc0
};

// src: PDB 1.10.155 (class, the default projectile origin member)
class MagicCaster
{
public:
    void GetDefaultProjectileOrigin(NiPoint3& arOrigin, TESObjectREFR* apRef);
};

// src: PDB 1.10.155 (class, the base, the constructor, the destructor and the caster and projectile-base accessors; flat otherwise)
class Projectile : public TESObjectREFR
{
public:
    Projectile(const ProjectileLaunchData& arLaunchData);
    virtual ~Projectile();
    static void operator delete(void* ptr) { MemoryManager::Instance().Deallocate(ptr, true); }
    MagicCaster* DetermineMagicCaster() const;
    BGSProjectile* GetProjectileBase() const;

    unsigned char unknown110[0x160];
};

void FUN_14040bd70(TESObjectREFR* apSelf, const NiPoint3& arAngle);   // TESObjectREFR::SetAngleOnReference

extern float DAT_145ad6da0;   // SQRT_2_OVER_2
extern unsigned int DAT_145ad6da4;   // guard for SQRT_2_OVER_2

class DECAL_CREATION_DATA;

// The decal group a grenade projectile owns: two flags and two arrays.
// src: PDB 1.10.155 (class, members with their element types, the two-flag constructor)
class BGSDecalGroup
{
public:
    BGSDecalGroup(bool abPermanent, bool abManualSaveLoad) : bPermanentGroup(abPermanent), bManualSaveLoad(abManualSaveLoad) {}

    bool bPermanentGroup;   // 0x00
    bool bManualSaveLoad;   // 0x01
    BSTArray<unsigned int, BSTArrayHeapAllocator> kDecalGroupA;    // 0x08
    BSTArray<DECAL_CREATION_DATA*, BSTArrayHeapAllocator> PendingDecalsA;    // 0x20
};

// src: RTTI (GrenadeProjectile; Projectile first)
class GrenadeProjectile : public Projectile
{
public:
    GrenadeProjectile(const ProjectileLaunchData& arLaunchData);
    virtual ~GrenadeProjectile();

    BGSDecalGroup* pDecalGroup;        // 0x270
    bool bCollisionGroupReset;         // 0x278
};

// src: PC_PDB_2019 0x140fb8880
GrenadeProjectile::GrenadeProjectile(const ProjectileLaunchData& arLaunchData) : Projectile(arLaunchData)
{
    bCollisionGroupReset = false;
    cFormType = 0x44;
    MagicCaster* pCaster = DetermineMagicCaster();   // the caster the shot came from, a call result used twice (the PDB lists no such local)
    BGSProjectile* pProjectileBase = GetProjectileBase();   // the projectile form, a call result used for the flag test and the proximity (the PDB lists no such local)
    if (pProjectileBase->IsFlagSet(BGSProjectile::EXPLOSION_ALT_TRIGGER) && pProjectileBase->Data.explosionProximity > 0.0f && pCaster) {
        NiPoint3 refAngle = NiPoint3::ZERO;
        NiMatrix3 rot;
        NiPoint3 pickOrigin;
        if (!(fabsf(arLaunchData.ContactNormal.z) < 1e-06f)) {
            NiPoint3 up = arLaunchData.ContactNormal;   // Q14: the contact normal copy, kept for the bytes (the PDB lists no such local); 1055 B with it (exact), 962 B with the launch data's member spelled at every use
            if ((DAT_145ad6da4 & 1) == 0) { DAT_145ad6da0 = 1.4142135f * 0.5f; DAT_145ad6da4 |= 1; }
            float fSign = 1.0f;   // the roll sign, flipped when the normal points down (the PDB lists no such local)
            NiPoint3 axis;   // the axis the roll is built around, chosen by the two branches (the PDB lists no such local)
            if (fabsf(up.z) < DAT_145ad6da0) {
                axis = NiPoint3::UNIT_Z;
            } else {
                pCaster->GetDefaultProjectileOrigin(pickOrigin, 0);
                axis = arLaunchData.Origin - pickOrigin;
                if (up.z < 0.0f)
                    fSign = -1.0f;
            }
            NiPoint3 r = axis.UnitCross(up);   // the unitized cross product, scaled by the sign and stored as the first row (the PDB lists no such local)
            NiPoint3 second(up.y * r.z - up.z * r.y, up.z * r.x - up.x * r.z, up.x * r.y - up.y * r.x);   // the contact normal crossed with the unitized cross product, the second row (the PDB lists no such local)
            second *= fSign;
            r *= fSign;
            rot.m_pEntry[0].v.x = r.x;
            rot.m_pEntry[0].v.y = r.y;
            rot.m_pEntry[0].v.z = r.z;
            rot.m_pEntry[0].v.w = 0.0f;
            rot.m_pEntry[1].v.x = second.x;
            rot.m_pEntry[1].v.y = second.y;
            rot.m_pEntry[1].v.z = second.z;
            rot.m_pEntry[1].v.w = 0.0f;
            rot.m_pEntry[2].v.x = up.x;
            rot.m_pEntry[2].v.y = up.y;
            rot.m_pEntry[2].v.z = up.z;
            rot.m_pEntry[2].v.w = 0.0f;
            rot.ToEulerAnglesZXY(refAngle.z, refAngle.x, refAngle.y);
        } else {
            refAngle.z = arLaunchData.ContactNormal.GetZAngleFromVector() + 3.1415927f;
            refAngle.x = -1.5707964f;
        }
        FUN_14040bd70(this, refAngle);
    }
    void* pMem = MemoryManager::Instance().Allocate(sizeof(BGSDecalGroup), 0, false);   // the decal group's storage, tested before the placement construction (the PDB lists no such local)
    pDecalGroup = pMem ? new (pMem) BGSDecalGroup(true, true) : 0;
}
}   // namespace f4m_140fb8880
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
