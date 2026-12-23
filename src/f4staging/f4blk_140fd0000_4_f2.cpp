// src/f4staging/f4blk_140fd0000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x140fd4e00
namespace f4m_140fd4e00 {
// Projectile::CastSpell  // src: PDB 1.10.155


struct HitData;
struct AIProcess;
struct MagicCaster;
struct MagicItem;
struct Actor;

// BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >  // src: PDB 1.10.155
struct RefHandle
{
    unsigned int iBits;
};

struct BSHandleRefObject  // src: PDB 1.10.155
{
    virtual void slot0();
    virtual void DeleteThis();  // src: PDB 1.10.155
    unsigned int m_uiRefCount;  // src: PDB 1.10.155

    void DecRefHandle()  // src: F4SE
    {
        if ((_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct TESForm  // src: PDB 1.10.155
{
    virtual void slot0();
    unsigned char pad08[0x12];   // 0x08
    unsigned char cFormType;     // 0x1a
    unsigned char pad1b[5];      // 0x1b
};

struct TESObjectREFR : TESForm, BSHandleRefObject  // src: PDB 1.10.155
{
};

struct ActorVtbl
{
    unsigned char pad00[0x600];
    bool(__fastcall *IsDead)(Actor *, bool);  // 0x600  // src: PDB 1.10.155 Actor::IsDead
};

struct Actor  // src: PDB 1.10.155
{
    ActorVtbl *vtable;          // 0x00
    unsigned char pad08[0x12];  // 0x08
    unsigned char cFormType;    // 0x1a
    unsigned char pad1b[0x2e5]; // 0x1b
    AIProcess *pCurrentProcess; // 0x300
};

struct MagicItemVtbl
{
    unsigned char pad00[0x348];
    int(__fastcall *GetCastingType)(MagicItem *);  // 0x348  // src: PDB 1.10.155 MagicItem::GetCastingType
    unsigned char pad350[8];                       // 0x350
    int(__fastcall *GetDelivery)(MagicItem *);     // 0x358  // src: PDB 1.10.155 MagicItem::GetDelivery
};

struct MagicItem  // src: PDB 1.10.155
{
    MagicItemVtbl *vtable;  // 0x00
};

struct BSPointerHandleSmartPointerBase
{
    BSPointerHandleSmartPointerBase() {}
    BSPointerHandleSmartPointerBase(const BSPointerHandleSmartPointerBase &) {}
};

struct BSPointerHandleSmartPointer : BSPointerHandleSmartPointerBase  // src: PDB 1.10.155
{
    TESObjectREFR *m_pObject;  // 0x00
};

struct Projectile  // src: PDB 1.10.155
{
    unsigned char pad00[0x180];
    NiPoint3 MovementDirection;   // 0x180
    unsigned char pad18c[0x1c];   // 0x18c
    RefHandle hShooter;           // 0x1a8
    unsigned char pad1ac[0x1c];   // 0x1ac
    MagicItem *pSpell;            // 0x1c8
    unsigned char pad1d0[0x90];   // 0x1d0
    unsigned __int64 uiFlags;     // 0x260

    // Projectile::CastSpell  // src: PDB 1.10.155
    void FUN_140fd4e00(TESObjectREFR *apTargetRef, const NiPoint3 *arHitLocation,
                       float afEffectiveness, float afAreaOverride);
};

extern const float DAT_142c48d68;
extern float DAT_143728a90;

MagicCaster *__fastcall FUN_140fd0850(const Projectile *);  // Projectile::DetermineMagicCaster  // src: PDB 1.10.155
 __declspec(noalias) void __fastcall FUN_14000ac90(const RefHandle *, BSPointerHandleSmartPointer *);  // BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer
bool __fastcall FUN_140e140f0(Actor *, Actor *, MagicItem *, bool, float *, float *,
                              bool);  // Actor::WouldSpellKill  // src: PDB 1.10.155
void __fastcall FUN_140e074f0(Actor *, Actor *, float, float, const NiPoint3 *, const NiPoint3 *,
                              bool, const HitData *);  // Actor::DoWeaponKillForce  // src: PDB 1.10.155
float __fastcall FUN_140660850(float, bool);  // CombatFormulas::GetDeathForce  // src: PDB 1.10.155
void __fastcall FUN_140e45f40(AIProcess *, float);  // AIProcess::SetDeathForce  // src: PDB 1.10.155
void __fastcall FUN_140e45fb0(AIProcess *, const NiPoint3 *);  // AIProcess::SetDeathForceDirection  // src: PDB 1.10.155
void __fastcall FUN_140c64a80(MagicCaster *, const NiPoint3 *, Projectile *, TESObjectREFR *, float,
                              float, bool, bool);  // MagicCaster::FindTargets  // src: PDB 1.10.155

void Projectile::FUN_140fd4e00(TESObjectREFR *apTargetRef, const NiPoint3 *arHitLocation,
                               float afEffectiveness, float afAreaOverride)
{
    MagicCaster *caster = FUN_140fd0850(this);

    if (caster != nullptr)
    {
    if (apTargetRef != nullptr)
    {
        Actor *target = apTargetRef->cFormType == 65 ? (Actor *)apTargetRef : nullptr;


            if (target != nullptr && this->pSpell->vtable->GetDelivery(this->pSpell) == 2
                && this->pSpell->vtable->GetCastingType(this->pSpell) == 1)
            {
                RefHandle aHandle;
                aHandle.iBits = this->hShooter.iBits;

                BSPointerHandleSmartPointer spshooter;
                spshooter.m_pObject = nullptr;
                FUN_14000ac90(&aHandle, &spshooter);

                TESObjectREFR *m_pObject = spshooter.m_pObject;
                Actor *shooter = nullptr;
                if (m_pObject != nullptr && m_pObject->cFormType == 65)
                    shooter = (Actor *)m_pObject;


                float fwhen = DAT_142c48d68;
                float fdamage = 0.0f;

                bool wouldKill = FUN_140e140f0(target, shooter, this->pSpell,
                                               (this->uiFlags >> 28) & 1, &fwhen, &fdamage, false);

                if (fwhen == 0.0f)
                {
                    if (target->vtable->IsDead(target, false))
                    {
                        FUN_140e074f0(target, shooter, fdamage, DAT_143728a90,
                                      &this->MovementDirection, arHitLocation, true, nullptr);
                    }
                    else if (wouldKill)
                    {
                        AIProcess *process = target->pCurrentProcess;
                        if (process != nullptr)
                        {
                            float forceMult = DAT_143728a90;
                            float deathForce = FUN_140660850(fdamage, true);
                            FUN_140e45f40(process, deathForce * forceMult);

                            FUN_140e45fb0(process, &this->MovementDirection);
                        }
                    }
                }

                if (m_pObject != nullptr)
                    m_pObject->DecRefHandle();
        }
    }

    FUN_140c64a80(caster, arHitLocation, this, apTargetRef, afEffectiveness, afAreaOverride,
                  false, false);
    }
}
}   // namespace f4m_140fd4e00
