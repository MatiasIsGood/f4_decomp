// src/f4staging/f4blk_140dc0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140dc8ed0
namespace f4m_140dc8ed0 {
// src: PC_PDB_2019 0x140dc8ed0 (<lambda_05b5fd17427c33d7929c150ba39f9616>::operator(), Actor.cpp; local "weap")
// The body of a lambda that visits the actor's equipped items. For a charging weapon
// (weapon type 7, or a positive charge time) it pushes the item's charge progress into the weapon graph variable of
// both biped anims. Kept as FUN_ since the lambda has no usable name; the captures are passed as its first argument.

class BSFixedString;
class TESForm;

// src: PC_PDB_2019 (BIPED_OBJECT)
enum BIPED_OBJECT
{
    BIPED_OBJECT_WEAPON = 0x29
};

// src: PC_PDB_2019 (BipedAnim)
class BipedAnim
{
public:
    bool SetBipObjectGraphVar(BIPED_OBJECT aeObject, const BSFixedString& arVariable, float afValue);
};

// src: PC_PDB_2019 (TBO_InstanceData, intrusively ref-counted)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData() throw();

    volatile long iRefCount;   // 08
};

// src: PC_PDB_2019 (TESObjectWEAP::InstanceData), only the fields used here
struct WeaponInstanceData
{
    char pad000[0xf8];
    float fChargeTime;          // 0f8
    char pad0fc[0x137 - 0xfc];
    unsigned char ucType;       // 137
};

// src: PC_PDB_2019 (TESObjectWEAP), only the fields used here
class TESObjectWEAP
{
public:
    char pad000[0x198];
    WeaponInstanceData weaponData;   // 198
};

// src: PC_PDB_2019 (BGSObjectInstance)
class BGSObjectInstance
{
public:
    BGSObjectInstance(const BGSObjectInstance& arOther) throw();
    ~BGSObjectInstance() throw()
    {
        TBO_InstanceData* pData = spInstanceData;
        if (pData && _InterlockedDecrement(&pData->iRefCount) == 0)
            delete pData;
    }

    TESForm* pObject;                   // 00
    TBO_InstanceData* spInstanceData;   // 08
};

struct Actor;

// src: PC_PDB_2019 (EquippedItem)
struct EquippedItem
{
    BGSObjectInstance kItem;   // 00
};

float GetEquippedWeaponChargeProgress(const EquippedItem* apItem, const Actor* apActor, bool abFirstPerson);

extern const BSFixedString DAT_1458d5340;   // the weapon charge graph variable name

// src: BSContainer::ForEachResult
namespace BSContainer {
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// what the lambda captured
struct ChargeCaptures
{
    const Actor* pActor;             // 00
    BipedAnim** ppBiped;             // 08
    BipedAnim** ppFirstPersonBiped;  // 10
};

BSContainer::ForEachResult FUN_140dc8ed0(const ChargeCaptures* apCaptures, const EquippedItem& arItem)
{
    BGSObjectInstance kInstance(arItem.kItem);
    if (kInstance.pObject) {
        TESObjectWEAP* weap = (TESObjectWEAP*)kInstance.pObject;
        if (weap->weaponData.ucType == 7
            || (kInstance.spInstanceData ? ((const WeaponInstanceData*)kInstance.spInstanceData)->fChargeTime : weap->weaponData.fChargeTime) > 0.0f) {
            float fProgress = GetEquippedWeaponChargeProgress(&arItem, apCaptures->pActor, false);
            if (*apCaptures->ppBiped)
                (*apCaptures->ppBiped)->SetBipObjectGraphVar(BIPED_OBJECT_WEAPON, DAT_1458d5340, fProgress);
            if (*apCaptures->ppFirstPersonBiped)
                (*apCaptures->ppFirstPersonBiped)->SetBipObjectGraphVar(BIPED_OBJECT_WEAPON, DAT_1458d5340, fProgress);
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140dc8ed0
