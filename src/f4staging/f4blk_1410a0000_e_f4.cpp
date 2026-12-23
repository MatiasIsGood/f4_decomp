// src/f4staging/f4blk_1410a0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1410aeac0
namespace f4m_1410aeac0 {
// src: PC_PDB_2019 0x1410aeac0

class TESForm {
public:
    __declspec(nothrow) virtual ~TESForm();
    volatile long refCount;
};

class TESObjectWEAP : public TESForm {
public:
    char unusedData[0xbc];
    float reach;
};

class TBO_InstanceData {
public:
    char unusedData[0x264];
    float reach;
};

class BGSObjectInstance {
public:
    TBO_InstanceData* instanceData;
    TESForm* form;

    BGSObjectInstance(const BGSObjectInstance& other);
    __declspec(nothrow) ~BGSObjectInstance()
    {
        TESForm* pForm = form;
        if (pForm && _InterlockedDecrement(&pForm->refCount) == 0) {
            delete pForm;
        }
    }
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
};

class TESObjectREFR {
public:
    float GetScale() const;
};

class Actor : public TESObjectREFR {
public:
    BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const;
};

class CombatFormulas {
public:
    static float CalcWeaponReach(float reach);
};

class CombatUtilities {
public:
    static float GetWeaponReach(Actor* apAttacker, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
};

float CombatUtilities::GetWeaponReach(Actor* apAttacker, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon)
{
    BGSObjectInstance weapon = arWeapon.instanceData ? arWeapon : apAttacker->GetUnarmedWeapon();

    float baseReach = weapon.form ? static_cast<TESObjectWEAP*>(weapon.form)->reach
                                  : weapon.instanceData->reach;
    return CombatFormulas::CalcWeaponReach(baseReach) * apAttacker->GetScale();
}
}   // namespace f4m_1410aeac0
