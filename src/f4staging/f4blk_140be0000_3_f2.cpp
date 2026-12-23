// src/f4staging/f4blk_140be0000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140be37c0
namespace f4m_140be37c0 {
float FUN_141b12ec0();

struct NiPointerTESObjectREFR {
    void* m_pObject;
};

struct NiPointerNiAVObject {
    void* m_pObject;
};

namespace VATSMenuPrivate {
struct PartInfo {
    const void* pPart;
    NiPointerNiAVObject spPartObj;
    uint8_t pad16[28];
    unsigned int fChanceToHit;
};

struct ActionInfo {
    NiPointerTESObjectREFR spTarget;
    const void* pPart;
    NiPointerNiAVObject spAimObj;
    int eAction;
    unsigned int uiNumRoundsToFire;
    unsigned int uiLoadedAmmoCount;
    float fActionPointCost;
    unsigned int fChanceToHit;
    float fDamageMult;
    bool bAttackSuccess;
    bool bCritical;

    ActionInfo(int aeAction, NiPointerTESObjectREFR const& aspTarget, PartInfo const& arTargetPart, unsigned int auiNumRoundsToFire, unsigned int auiLoadedAmmoCount, float afCost);
};
}

// src: PC_PDB_2019 0x140be37c0
VATSMenuPrivate::ActionInfo::ActionInfo(int aeAction, NiPointerTESObjectREFR const& aspTarget, VATSMenuPrivate::PartInfo const& arTargetPart, unsigned int auiNumRoundsToFire, unsigned int auiLoadedAmmoCount, float afCost)
{
    void* target = aspTarget.m_pObject;
    spTarget.m_pObject = target;
    target = aspTarget.m_pObject;
    if (target != nullptr) {
        _InterlockedIncrement((long*)((uint8_t*)target + 0x28));
    }
    spTarget.m_pObject = target;

    pPart = arTargetPart.pPart;

    void* aim = arTargetPart.spPartObj.m_pObject;
    spAimObj.m_pObject = aim;
    aim = arTargetPart.spPartObj.m_pObject;
    if (aim != nullptr) {
        _InterlockedIncrement((long*)((uint8_t*)aim + 0x8));
    }
    spAimObj.m_pObject = aim;

    eAction = aeAction;
    uiNumRoundsToFire = auiNumRoundsToFire;
    uiLoadedAmmoCount = auiLoadedAmmoCount;
    fActionPointCost = afCost;
    fChanceToHit = arTargetPart.fChanceToHit;
    fDamageMult = 1.0f;
    bCritical = false;

    float chance = *((float*)&fChanceToHit);
    if (chance > 0.0f) {
        float roll = FUN_141b12ec0();
        if (roll <= chance) {
            bAttackSuccess = true;
            return;
        }
    }
    bAttackSuccess = false;
}
}   // namespace f4m_140be37c0
