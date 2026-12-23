// src/f4staging/f4blk_140c50000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140c52a00
namespace f4m_140c52a00 {
struct Actor;
struct MagicItem;
struct ActorValueInfo;

extern "C" {
extern unsigned char DAT_143786494[];

bool FUN_140c73730(MagicItem* pSpell, int eCastingSource);
const ActorValueInfo* FUN_140c73650(MagicItem* pSpell, int eCastingSource);
void FUN_140c550b0(Actor* pCaster, unsigned int eAction);
}

struct ActorMagicCaster;

// Subset of the ActorMagicCaster vtable used here. // src: PDB 1.10.155
struct ActorMagicCasterVtbl
{
    void* pad0[0x68 / 8];                                             // 0x00
    Actor* (__fastcall* GetCasterAsActor)(ActorMagicCaster* pCaster); // 0x68
};

// Fields of ActorMagicCaster this function reads. // src: PDB 1.10.155
struct ActorMagicCaster
{
    ActorMagicCasterVtbl* vtable;                             // 0x00
    char pad08[0x20];                                         // 0x08
    MagicItem* pCurrentSpell;                                 // 0x28
    int eState;                                               // 0x30 MagicCaster::State
    char pad34[0x84];                                         // 0x34
    Actor* pCasterActor;                                      // 0xb8
    char padC0[0x10];                                         // 0xc0
    void (__fastcall* pfInterruptHandler)(Actor* pCaster);    // 0xd0
    char padD8[0x18];                                         // 0xd8
    float fCostCharged;                                       // 0xf0
    int eCastingSource;                                       // 0xf4 MagicSystem::CastingSource
    unsigned int uiFlags;                                     // 0xf8
};

struct ActorValueOwner;

// Subset of the ActorValueOwner vtable used here. // src: PDB 1.10.155
struct ActorValueOwnerVtbl
{
    void* slots00to28[6];                                                                                 // 0x00
    void (__fastcall* ModActorValue)(ActorValueOwner* pOwner, int eModifier, const ActorValueInfo* pInfo, float fDelta); // 0x30
};

struct ActorValueOwner
{
    ActorValueOwnerVtbl* vtable; // 0x00
};

struct Actor
{
    char pad0[0x58];                 // 0x00
    ActorValueOwner actorValueOwner; // 0x58
};

// Action recorded for each casting source. // src: PDB 1.10.155
struct SourceActionMap
{
    unsigned int eInterruptAction; // 0x00
    char pad04[0x0c];              // 0x04
};

// ActorMagicCaster::InterruptCastImpl // src: PC_PDB_2019 0x140c52a00
void FUN_140c52a00(ActorMagicCaster* pCaster, bool abRefund)
{
    MagicItem* pCurrentSpell = pCaster->pCurrentSpell;

    if (abRefund && FUN_140c73730(pCurrentSpell, pCaster->eCastingSource) && 0.0f < pCaster->fCostCharged)
    {
        if ((unsigned int)(pCaster->eState - 1) <= 3 || pCaster->eState == 6)
        {
            const ActorValueInfo* pResource = FUN_140c73650(pCurrentSpell, pCaster->eCastingSource);
            if (pResource != nullptr)
            {
                Actor* pActor = pCaster->vtable->GetCasterAsActor(pCaster);
                pActor->actorValueOwner.vtable->ModActorValue(&pActor->actorValueOwner, 2, pResource, pCaster->fCostCharged);
            }
        }
    }

    // The second interrupt pass only flips the state bits: bit 5 is raised and bit 4 lowered.
    unsigned int uiFlags = pCaster->uiFlags;
    if (((unsigned char)(uiFlags >> 4) & 1) == 0 || ((unsigned char)(uiFlags >> 5) & 1) != 0)
    {
        int eCastingSource = pCaster->eCastingSource;
        Actor* pActor = pCaster->vtable->GetCasterAsActor(pCaster);
        if ((unsigned int)(eCastingSource - 3) > 1)
        {
            SourceActionMap* pMap = (SourceActionMap*)DAT_143786494;
            unsigned int eAction = pMap[eCastingSource].eInterruptAction;
            if (eAction != 0x18a)
                FUN_140c550b0(pActor, eAction);
        }
    }
    else
    {
        pCaster->uiFlags = (uiFlags & ~0x10u) | 0x20u;
    }

    void (__fastcall* pfInterruptHandler)(Actor*) = pCaster->pfInterruptHandler;
    if (pfInterruptHandler != nullptr)
        pfInterruptHandler(pCaster->pCasterActor);

    pCaster->uiFlags &= 0xfffffffcu;
}
}   // namespace f4m_140c52a00
