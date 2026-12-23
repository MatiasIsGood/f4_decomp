// src/f4staging/f4blk_140da0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140da5e20
namespace f4m_140da5e20 {
extern "C" const float DAT_142c48d60;
extern "C" const float DAT_142c5442c;
extern "C" const float DAT_142c69640;
extern "C" float DAT_1437927f0;
extern "C" unsigned char DAT_1437928c8;
extern "C" unsigned char DAT_1438cc980[];
extern "C" unsigned DAT_1438cce00;
extern "C" void* DAT_1459d6fd0;
extern "C" void* DAT_145aa4388;

struct HitData;
struct Actor;
struct NiAVObject;
struct AIProcess;

struct BGSEquipIndex {
    unsigned int uiIndex;      // src: PDB 1.10.155
};

struct HitData {
    char pad0[0xc4];
    unsigned int uiFlags;      // src: PDB 1.10.155
    BGSEquipIndex equipIndex;  // src: PDB 1.10.155
};

struct TBO_InstanceData {
    void* vtable;
    volatile long refCount;    // src: PDB 1.10.155
};

struct WeaponInstance {
    void* pObject;                    // src: PDB 1.10.155
    TBO_InstanceData* spInstanceData; // src: PDB 1.10.155
};

struct BipedAnim {
    volatile long refCount;    // src: PDB 1.10.155
};

struct BipedPtr {
    BipedAnim* pPtr;           // src: PDB 1.10.155
};

struct NiChildEntry {
    NiAVObject* m_pObject;     // src: PDB 1.10.155
};

struct NiNode {
    char pad0[0x128];
    NiChildEntry* m_pBase;     // src: PDB 1.10.155
    unsigned short pad130;
    unsigned short m_usSize;   // src: PDB 1.10.155
};

struct VTable {
    char pad0[0x508];
    BipedPtr* (__fastcall* getBipedWithFlag)(void* self, bool flag);
    BipedPtr* (__fastcall* getBiped)(void* self);
};

struct TESRace {
    char pad0[0x1a0];
    unsigned int iFlags;       // src: PDB 1.10.155
};

struct Actor {
    void* vtable;
    char pad0[0x2f8];
    void* pCurrentProcess;     // src: PDB 1.10.155
    char pad308[0x110];
    TESRace* pRace;            // src: PDB 1.10.155

    void CreateBloodOnWeapon(float afDamage, const HitData& arHitData, Actor* apTarget); // src: PC_PDB_2019 0x140da5e20
};

extern "C" WeaponInstance* FUN_140dffd00(Actor* self, WeaponInstance* out, unsigned int index);
extern "C" void* FUN_140e70ef0(void* process, const Actor* actor, const BipedPtr* biped, unsigned int index);
extern "C" void* FUN_140738ec0(NiAVObject* object);
extern "C" void FUN_140739330(void* effect, float amount);
extern "C" float FUN_141b12e50(float minValue, float maxValue);
extern "C" void FUN_1400acad0(BipedPtr* self, const BipedPtr* other);
extern "C" void FUN_1401bdc10(BipedAnim* self);
extern "C" void FUN_141b0f450(unsigned char* buffer, unsigned* fence);
extern "C" void FUN_141b0f2e0(unsigned char* buffer, BipedAnim* ptr, bool clear);

void Actor::CreateBloodOnWeapon(float afDamage, const HitData& arHitData, Actor* apTarget)
{
    if (DAT_1437928c8 != 0)
        return;

    AIProcess* pCurrentProcess = (AIProcess*)this->pCurrentProcess;
    BGSEquipIndex equipIndex = arHitData.equipIndex;
    if (apTarget == nullptr)
        return;

    TESRace* pRace = apTarget->pRace;
    if (pRace == nullptr || ((unsigned char)(pRace->iFlags >> 0x19) & 1) != 0 || pCurrentProcess == nullptr ||
        ((unsigned char)(arHitData.uiFlags >> 0xf) & 1) != 0)
        return;

    WeaponInstance weapon;
    WeaponInstance* currentWeapon = FUN_140dffd00(this, &weapon, equipIndex.uiIndex);
    TBO_InstanceData* instanceData = weapon.spInstanceData;
    void* weaponObject = currentWeapon->pObject;
    if (instanceData != nullptr && _InterlockedDecrement(&instanceData->refCount) == 0) {
        void** vtable = (void**)instanceData->vtable;
        ((void (__fastcall*)(TBO_InstanceData*, int))vtable[0])(instanceData, 1);
    }
    if (weaponObject == nullptr || ((unsigned char)(arHitData.uiFlags >> 0x12) & 1) == 0)
        return;

    BipedPtr* bipedResult;
    if (this == DAT_1459d6fd0) {
        void* playerObject = DAT_145aa4388;
        VTable* vt = *(VTable**)playerObject;
        bipedResult = vt->getBipedWithFlag(playerObject, false);
    } else {
        VTable* vt = *(VTable**)this;
        bipedResult = vt->getBiped(this);
    }

    BipedPtr spbiped;
    spbiped.pPtr = bipedResult->pPtr;
    if (bipedResult->pPtr != nullptr)
        _InterlockedIncrement(&bipedResult->pPtr->refCount);

    {
        NiNode* weaponBone = (NiNode*)FUN_140e70ef0(pCurrentProcess, this, &spbiped, equipIndex.uiIndex);
        if (weaponBone == nullptr || weaponBone->m_usSize == 0)
            goto release;
        NiAVObject* boneObject = weaponBone->m_pBase->m_pObject;
        if (boneObject == nullptr)
            goto release;

        float minBloodDamage = DAT_1437927f0;
        float minDamage = DAT_142c48d60;
        if (minBloodDamage >= minDamage)
            minDamage = minBloodDamage;
        if (!(afDamage > minDamage))
            goto release;

        void* effect = FUN_140738ec0(boneObject);
        float bloodSize = FUN_141b12e50(DAT_142c5442c, DAT_142c69640);
        FUN_140739330(effect, bloodSize);

        if (this == DAT_1459d6fd0) {
            void* playerObject = DAT_145aa4388;
            VTable* vt = *(VTable**)playerObject;
            BipedPtr* playerBiped = vt->getBipedWithFlag(playerObject, true);
            FUN_1400acad0(&spbiped, playerBiped);
            NiNode* playerBone = (NiNode*)FUN_140e70ef0(pCurrentProcess, this, &spbiped, equipIndex.uiIndex);
            if (playerBone != nullptr && playerBone->m_usSize != 0) {
                NiAVObject* playerBoneObject = playerBone->m_pBase->m_pObject;
                if (playerBoneObject != nullptr) {
                    void* playerEffect = FUN_140738ec0(playerBoneObject);
                    FUN_140739330(playerEffect, bloodSize);
                }
            }
        }
    }

release:
    BipedAnim* owned = spbiped.pPtr;
    if (owned != nullptr && _InterlockedDecrement(&owned->refCount) == 0) {
        FUN_1401bdc10(owned);
        if (DAT_1438cce00 != 2u)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, owned, false);
    }
}
}   // namespace f4m_140da5e20
