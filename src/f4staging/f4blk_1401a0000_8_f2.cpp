// src/f4staging/f4blk_1401a0000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <math.h>

// @f4 0x1401a8830
namespace f4m_1401a8830 {
class Actor;
class ExtraDataList;
class TBO_InstanceData;
class TESBoundObject : public TESForm {};

class MagicItem {
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04(); virtual void Unk05();
    virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09(); virtual void Unk0a(); virtual void Unk0b();
    virtual void Unk0c(); virtual void Unk0d(); virtual void Unk0e(); virtual void Unk0f(); virtual void Unk10(); virtual void Unk11();
    virtual void Unk12(); virtual void Unk13(); virtual void Unk14(); virtual void Unk15(); virtual void Unk16(); virtual void Unk17();
    virtual void Unk18(); virtual void Unk19(); virtual void Unk1a(); virtual void Unk1b(); virtual void Unk1c(); virtual void Unk1d();
    virtual void Unk1e(); virtual void Unk1f(); virtual void Unk20(); virtual void Unk21(); virtual void Unk22(); virtual void Unk23();
    virtual void Unk24(); virtual void Unk25(); virtual void Unk26(); virtual void Unk27(); virtual void Unk28(); virtual void Unk29();
    virtual void Unk2a(); virtual void Unk2b(); virtual void Unk2c(); virtual void Unk2d(); virtual void Unk2e(); virtual void Unk2f();
    virtual void Unk30(); virtual void Unk31(); virtual void Unk32(); virtual void Unk33(); virtual void Unk34(); virtual void Unk35();
    virtual void Unk36(); virtual void Unk37(); virtual void Unk38(); virtual void Unk39(); virtual void Unk3a(); virtual void Unk3b();
    virtual void Unk3c(); virtual void Unk3d(); virtual void Unk3e(); virtual void Unk3f(); virtual void Unk40(); virtual void Unk41();
    virtual void Unk42(); virtual void Unk43(); virtual void Unk44(); virtual void Unk45(); virtual void Unk46(); virtual void Unk47();
    virtual void Unk48(); virtual void Unk49(); virtual void Unk4a(); virtual void Unk4b(); virtual void Unk4c(); virtual void Unk4d();
    virtual void Unk4e(); virtual void Unk4f(); virtual void Unk50(); virtual void Unk51(); virtual void Unk52(); virtual void Unk53();
    virtual void Unk54(); virtual void Unk55(); virtual void Unk56(); virtual void Unk57(); virtual void Unk58(); virtual void Unk59();
    virtual void Unk5a(); virtual void Unk5b(); virtual void Unk5c(); virtual void Unk5d(); virtual void Unk5e(); virtual void Unk5f();
    virtual void Unk60(); virtual void Unk61(); virtual void Unk62(); virtual void Unk63(); virtual void Unk64(); virtual void Unk65();
    virtual void Unk66(); virtual void Unk67(); virtual void Unk68();
    virtual int GetCastingType() const;

    float GetCost(Actor* apActor) const;
};
class EnchantmentItem : public MagicItem {};

class ExtraDataList {
public:
    float GetHealthPerc() const;
    TBO_InstanceData* GetInstanceData() const;
};

class TESEnchantableForm {
public:
    static EnchantmentItem* GetFormEnchanting(TESForm* apForm, const ExtraDataList* apExtra);
    static unsigned short GetFormBaseCharge(TESForm* apForm, const ExtraDataList* apExtra);
};
class TESValueForm {
public:
    static int GetFormValue(const TESForm* apForm, const TBO_InstanceData* apData);
};
namespace GamePlayFormulas {
float CalculateItemValue(float afBaseValue, float afItemHealth);
float CalculateEnchantmentCost(float afBaseCost, float afEnchantpoints, float afMagicEffectpoints);
}

inline float RoundToFloat(float afValue)
{
    int iValue = static_cast<int>(afValue);
    return static_cast<float>(iValue + ((afValue - static_cast<float>(iValue)) >= 0.5f ? 1 : 0));
}

namespace BGSInventoryItemUtils {
// src: PC_PDB_2019 0x1401a8830
int GetInventoryValue(TESBoundObject* apBaseObj, const ExtraDataList& arExtra)
{
    EnchantmentItem* pEnchantment = TESEnchantableForm::GetFormEnchanting(apBaseObj, &arExtra);
    float fHealth = arExtra.GetHealthPerc();
    if (fHealth < 1.0f)
        fHealth = 1.0f;
    float fValue = GamePlayFormulas::CalculateItemValue(static_cast<float>(TESValueForm::GetFormValue(apBaseObj, arExtra.GetInstanceData())), fHealth);
    if (fValue > 0.0f && fValue < 1.0f)
        fValue = ceilf(fValue);
    int iValue = static_cast<int>(RoundToFloat(fValue));
    if (pEnchantment && iValue > 0) {
        if (pEnchantment->GetCastingType() == 0) {
            iValue += static_cast<int>(RoundToFloat(pEnchantment->GetCost(0)));
        } else {
            float fBaseCharge = static_cast<float>(TESEnchantableForm::GetFormBaseCharge(apBaseObj, &arExtra));
            iValue = static_cast<int>(GamePlayFormulas::CalculateEnchantmentCost(static_cast<float>(iValue), fBaseCharge, pEnchantment->GetCost(0)));
        }
    }
    return iValue;
}
}
}   // namespace f4m_1401a8830
