// src/f4staging/f4blk_140fc0000_4_f2_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x140fc4b80
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140fc4b80 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

extern "C" __declspec(thread) unsigned char DAT_146a8d539;   // per-thread flag: the physics world is already locked

extern const NiPoint3 DAT_145c08da0;   // NiPoint3::ZERO  // src: PDB 1.10.155

extern SettingT<GameSettingCollection> fArrowBounceLinearSpeed;   // src: PC_PDB_2019

void FUN_140df4090(NiPoint3& arVector);   // static NiPoint3::UnitizeVector (not declared by NiPoint3.h)

class hknpBSWorld;
extern "C" void FUN_141d6d890(hknpBSWorld* apWorld);   // hknpBSWorld::markForWrite
extern "C" void FUN_141d6d8b0(hknpBSWorld* apWorld);   // hknpBSWorld::unmarkForWrite
extern "C" void FUN_141d6d8f0(hknpBSWorld* apWorld);   // hknpBSWorld::unmarkForRead

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& arPointer);

    T* m_pObject;
};

class NiPoint4
{
public:
    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3  // src: PDB 1.10.155
{
public:
    bool Inverse(NiMatrix3& arInverse) const;

    NiPoint4 m_pEntry[3];
};

class NiTransform  // src: PDB 1.10.155
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiCamera;

class NiUpdateData  // src: PDB 1.10.155
{
public:
    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class NiCollisionObject  // src: PDB 1.10.155
{
public:
    void* __vftable;
    unsigned char pad08[0x10];
    unsigned short m_uFlags;   // +0x18
};

class CFilter  // src: PDB 1.10.155
{
public:
    CFilter();   // user-declared: CFilter is returned through a hidden pointer

    unsigned int uiFilter;
};

class bhkNPCollisionObject;

struct bhkNPCollisionObject_vtbl  // src: PDB 1.10.155
{
    void* slots[48];
    bool (*SetCollisionFilterInfo)(bhkNPCollisionObject* apThis, CFilter aFilter);
};

class bhkNPCollisionObject : public NiCollisionObject  // src: PDB 1.10.155
{
public:
    CFilter GetCollisionFilterInfo() const;
};

class NiAVObject  // src: PDB 1.10.155
{
public:
    void SetCollisionObject(NiCollisionObject* apCollisionObject);
    void Update(NiUpdateData& arData);

    unsigned char pad00[0x30];
    NiTransform m_kLocal;   // +0x30
    NiTransform m_kWorld;   // +0x70
};

struct hknpMotionPropertiesId
{
    enum Preset
    {
        STATIC = 0,
        DYNAMIC = 1,
    };
};

struct bhkIAddToWorld;

class bhkWorld  // src: PDB 1.10.155
{
public:
    bool AddObjects(NiAVObject* apObject, bool abRecurse, bool abEnable, unsigned int auiGroup, bool abForce, const bhkIAddToWorld* apAdd);
    static bool SetMotion(NiAVObject* apObject, hknpMotionPropertiesId::Preset aePreset, bool abRecurse, bool abForce, bool abAllowActivate);
    static bool EnableCollision(NiAVObject* apObject, bool abEnable, bool abRecurse, bool abForce);

    unsigned char pad00[0x60];
    hkRefPtr<hknpBSWorld> spWorldNP;   // +0x60
};

namespace bhkUtilFunctions
{
    void AddVelocity(NiAVObject* apObject, const NiPoint3& arVelocity, bool abRecurse);
    void AddAngularVelocity(NiAVObject* apObject, const NiPoint3& arVelocity, bool abRecurse);
}

class TESObjectCELL
{
public:
    bhkWorld* GetbhkWorld() const;
};

struct LOADED_REF_DATA  // src: PDB 1.10.155
{
    unsigned char pad00[0x20];
    unsigned short iFlags;   // +0x20
};

class BGSProjectile  // src: PDB 1.10.155
{
public:
    unsigned char pad00[0xc8];
    float fSpeed;   // +0xc8, data.fSpeed
};

class TESObjectREFR;
class Projectile;

struct Projectile_vtbl  // src: PDB 1.10.155
{
    void* slots[132];
    bool (*DetachHavok)(Projectile* apThis, NiAVObject* apObject);   // slot 132
    void* slots133[7];
    NiAVObject* (*Get3D)(Projectile* apThis);                         // slot 140
};

class Projectile  // src: PDB 1.10.155
{
public:
    struct ImpactData
    {
        NiPoint3 location;   // +0x00
        NiPoint3 normal;     // +0x0c
    };

    struct ImpactDataArray : BSTArrayHeapAllocator, BSTArrayBase
    {
    };

    void Kill();
    BGSProjectile* GetProjectileBase() const;

protected:
    void DropRef();

public:
    Projectile_vtbl* __vftable;
    unsigned char pad008[0xb0];
    TESObjectCELL* pParentCell;                       // +0xb8
    unsigned char pad0c0[0x30];
    LOADED_REF_DATA* pLoadedData;                     // +0xf0
    unsigned char pad0f8[0x18];
    ImpactDataArray ImpactsA;                         // +0x110
    unsigned char pad128[0x48];
    NiPointer<bhkNPCollisionObject> spCollisionObject;   // +0x170
    NiPointer<TESObjectREFR> spDroppedRefr;           // +0x178
    NiPoint3 MovementDirection;                       // +0x180
    unsigned char pad18c[0xd4];
    unsigned long long uiFlags;                       // +0x260
    unsigned char pad268[0x48];
};

class MissileProjectile : public Projectile  // src: PDB 1.10.155
{
protected:
    bool ProcessBounce();

public:
    NiPointer<bhkNPCollisionObject> spModelCollision;   // +0x2b0
};

// Turns an arrow that hit something into a free physics object bouncing off the impact surface.
// src: PC_PDB_2019 0x140fc4b80
bool MissileProjectile::ProcessBounce()
{
    if (ImpactsA.size != 0)
    {
        uiFlags |= 4;
        if (spDroppedRefr.m_pObject != nullptr)
        {
            DropRef();
            Kill();
            return true;
        }

        NiAVObject* p3D = __vftable->Get3D(this);
        bhkWorld* pWorld = pParentCell ? pParentCell->GetbhkWorld() : nullptr;
        if (p3D != nullptr && pWorld != nullptr && spModelCollision.m_pObject != nullptr)
        {
            __vftable->DetachHavok(this, nullptr);
            p3D->SetCollisionObject(spModelCollision.m_pObject);
            spModelCollision.m_pObject->m_uFlags |= 0xc;
            spCollisionObject = spModelCollision;

            ImpactData* pImpact = static_cast<ImpactData*>(ImpactsA.data);
            p3D->m_kLocal.m_Translate = pImpact->location;
            NiUpdateData UpdateData;
            UpdateData.fTime = 0.0f;
            UpdateData.pCamera = nullptr;
            UpdateData.Flags = 0;
            UpdateData.RenderObjects = 0;
            UpdateData.FadeNodeDepth = 0;
            p3D->Update(UpdateData);

            // Reflect the incoming direction off the impact normal and scale it to the bounce speed.
            NiPoint3& normal = pImpact->normal;
            NiPoint3 reflectedVelocity(DAT_145c08da0);
            {
                NiPoint3 force = MovementDirection * -1.0f;
                FUN_140df4090(force);
                FUN_140df4090(normal);
                float dot = normal.x * force.x + normal.y * force.y + normal.z * force.z;
                reflectedVelocity = (normal * dot - force) * 2.0f + force;
            }
            float speed = fArrowBounceLinearSpeed.uValue.f;
            speed *= GetProjectileBase()->fSpeed;
            reflectedVelocity *= speed;

            // Spin the arrow about the axis perpendicular to the normal (in the arrow's local frame).
            NiPoint3 angularVelocity(DAT_145c08da0);
            NiMatrix3 invrot;
            __vftable->Get3D(this)->m_kWorld.m_Rotate.Inverse(invrot);
            {
                NiPoint3 force;
                NiPoint3 impactNormal;   // Q14: member copy order and the y-first terms below keep the original load order
                impactNormal.y = normal.y;
                impactNormal.x = normal.x;
                impactNormal.z = normal.z;
                NiPoint3 accum(impactNormal.y * invrot.m_pEntry[1].x + impactNormal.x * invrot.m_pEntry[0].x + impactNormal.z * invrot.m_pEntry[2].x,
                               impactNormal.y * invrot.m_pEntry[1].y + impactNormal.x * invrot.m_pEntry[0].y + impactNormal.z * invrot.m_pEntry[2].y,
                               impactNormal.y * invrot.m_pEntry[1].z + impactNormal.x * invrot.m_pEntry[0].z + impactNormal.z * invrot.m_pEntry[2].z);
                force.x = accum.x;
                force.z = accum.z;
                float absY = fabsf(accum.y);
                if (absY > fabsf(accum.z))
                {
                    float sign = -1.0f;
                    if (accum.z > 0.0f)
                        sign = 1.0f;
                    else if (accum.z >= 0.0f)
                        sign = 0.0f;
                    force.z = sign * absY;
                }
                force.y = 0.0f;
                FUN_140df4090(force);

                const NiMatrix3& rot = p3D->m_kWorld.m_Rotate;
                NiPoint3 axis(-force.z, 0.0f, -force.x);
                angularVelocity = NiPoint3(axis.x * rot.m_pEntry[0].x + axis.y * rot.m_pEntry[1].x + axis.z * rot.m_pEntry[2].x,
                                           axis.x * rot.m_pEntry[0].y + axis.y * rot.m_pEntry[1].y + axis.z * rot.m_pEntry[2].y,
                                           axis.x * rot.m_pEntry[0].z + axis.y * rot.m_pEntry[1].z + axis.z * rot.m_pEntry[2].z)
                                * fArrowBounceLinearSpeed.uValue.f;
            }

            // Write-lock the Havok world unless this thread already holds it.
            hknpBSWorld* pLockedWorld;
            int lockMode = 1;
            if (DAT_146a8d539 == 0)
            {
                pLockedWorld = pWorld->spWorldNP.val();
                if (pLockedWorld != nullptr)
                    FUN_141d6d890(pLockedWorld);
            }
            else
            {
                pLockedWorld = nullptr;
                lockMode = 2;
            }

            bhkWorld::SetMotion(p3D, hknpMotionPropertiesId::DYNAMIC, true, false, true);
            pWorld->AddObjects(p3D, true, true, 0, false, nullptr);
            CFilter filter = spModelCollision.m_pObject->GetCollisionFilterInfo();
            filter.uiFilter = (filter.uiFilter & 0xffffff80) | 4;
            bhkNPCollisionObject* pModelCollision = spModelCollision.m_pObject;
            reinterpret_cast<bhkNPCollisionObject_vtbl*>(pModelCollision->__vftable)->SetCollisionFilterInfo(pModelCollision, filter);
            bhkWorld::EnableCollision(p3D, true, true, false);
            bhkUtilFunctions::AddVelocity(p3D, reflectedVelocity, true);
            bhkUtilFunctions::AddAngularVelocity(p3D, angularVelocity, true);

            if (pLockedWorld != nullptr)
            {
                if (lockMode == 0)
                    FUN_141d6d8f0(pLockedWorld);
                else
                    FUN_141d6d8b0(pLockedWorld);
            }

            if (pLoadedData != nullptr)
                pLoadedData->iFlags |= 1;
        }
        else
        {
            Kill();
        }
    }
    return true;
}
}   // namespace f4m_140fc4b80
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
