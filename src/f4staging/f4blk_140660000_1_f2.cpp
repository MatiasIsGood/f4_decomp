// src/f4staging/f4blk_140660000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140661ac0
namespace f4m_140661ac0 {
extern "C" const float DAT_142c48d60;

// src: PC_PDB_2019 0x140661ac0
class Actor;
class TESObjectWEAP {
public:
    char pad268[0x268];
    float fRangeMin;
    float fRangeMax;
    char pad270[8];
    float fRangeBase;
};
struct WeaponInstanceData {
    char padD0[0xd0];
    float fRangeMin;
    float fRangeMax;
    char padD8[8];
    float fRangeBase;
};
class BGSObjectInstance {
public:
    TESObjectWEAP* object;
    WeaponInstanceData* instanceData;
};
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
};
struct BGSEntryPoint {
    enum ENTRY_POINT { kWeaponRange = 0x8d };
    static bool HandleEntryPoint(ENTRY_POINT, Actor*, ...);
};
class CombatFormulas {
public:
    static float CalcWeaponRangeDamageMult(
        Actor* apShooter,
        BGSObjectInstanceT<TESObjectWEAP> const& arWeapon,
        float afDistance);
};

float CombatFormulas::CalcWeaponRangeDamageMult(
    Actor* apShooter,
    BGSObjectInstanceT<TESObjectWEAP> const& arWeapon,
    float afDistance)
{
    float one = DAT_142c48d60;
    float base = 0.0f;
    float factor = one;
    if (arWeapon.object) {
        if (arWeapon.instanceData)
            base = arWeapon.instanceData->fRangeBase;
        else
            base = arWeapon.object->fRangeBase;

        float entry = one;
        if (apShooter)
            BGSEntryPoint::HandleEntryPoint(
                BGSEntryPoint::kWeaponRange, apShooter, &arWeapon, &entry);

        float low = arWeapon.instanceData
            ? arWeapon.instanceData->fRangeMin : arWeapon.object->fRangeMin;
        low *= entry;
        float high = arWeapon.instanceData
            ? arWeapon.instanceData->fRangeMax : arWeapon.object->fRangeMax;
        high *= entry;

        if (afDistance <= low)
            factor = one;
        else if (afDistance >= high)
            factor = 0.0f;
        else if (high == low)
            factor = one;
        else
            factor = (high - afDistance) / (high - low);
    }
    return (one - base) * factor + base;
}
}   // namespace f4m_140661ac0
