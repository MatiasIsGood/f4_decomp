// src/f4staging/f4blk_140650000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "ActorValue.h"
#include "ActorValueOwner.h"
#include <math.h>
#include <cmath>

// @f4 0x14065fa90
namespace f4m_14065fa90 {
// src: PC_PDB_2019 0x14065fa90

class TESObjectREFR
{
  public:
    unsigned char pad00[0x58];
    ActorValueOwner avOwner;
    unsigned char pad60[0xb0];

  private:
    static TESObjectREFR *pPlayerRefr;
    friend class CombatFormulas;
};

class Actor : public TESObjectREFR
{
};

class TESObjectWEAPData
{
  public:
    unsigned char pad00[0xc8];
    float fSpeed; // 0xc8
    unsigned char padCC[0x44];
    unsigned int uiFlagsPad : 22;
    unsigned int bFlag22 : 1; // 0x110 bit 22
    unsigned char pad114[0x23];
    signed char cAnimType; // 0x137
};

class TESObjectWEAPBase
{
  public:
    virtual ~TESObjectWEAPBase();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
};

class TESObjectWEAP : public TESObjectWEAPBase
{
  public:
    // slot 87 at +0x2b8
    virtual TESObjectWEAPData *GetDefaultInstanceData() const;
    unsigned char pad08[0x258];
    float fSpeed; // 0x260
    unsigned char pad264[0x44];
    unsigned int uiFlagsPad : 22;
    unsigned int bFlag22 : 1; // 0x2a8 bit 22
};

class BGSObjectInstance
{
  public:
    TESObjectWEAP *pObject;
    TESObjectWEAPData *pInstanceData;
};

template <class T> class BGSObjectInstanceT : public BGSObjectInstance
{
};

class BGSEquipIndex
{
  public:
    unsigned int uiIndex;
};

class VATS
{
  public:
    unsigned char pad00[0x40];
    int iMode;
};
extern VATS *DAT_1458e2a30;
extern float DAT_143728dc0;
extern float DAT_143726d50;

class CombatFormulas
{
  public:
    static float CalcWeaponAnimationSpeed(const Actor *apActor, const BGSObjectInstanceT<TESObjectWEAP> &arWeapon,
                                          BGSEquipIndex aEquipIndex);
};

float CombatFormulas::CalcWeaponAnimationSpeed(const Actor *apActor,
                                               const BGSObjectInstanceT<TESObjectWEAP> &arWeapon,
                                               BGSEquipIndex aEquipIndex)
{
    // Q14: Keep the default speed and the computed speed on a single return path.
    float fSpeed = 1.0f;
    if (arWeapon.pObject && apActor)
    {

        const ActorValueInfo *pAV = aEquipIndex.uiIndex ? ActorValue::QInstance().pLEFT_WEAPON_SPEED_MULT
                                                        : ActorValue::QInstance().pWEAPON_SPEED_MULT;
        float fRawMult = apActor->avOwner.GetActorValue(*pAV);
        float fSpeedMult = (fRawMult > 0.0f && fabsf(fRawMult) > 0.001f) ? fRawMult : 1.0f;

        TESObjectWEAPData *pData = arWeapon.pInstanceData
                                       ? arWeapon.pInstanceData
                                       : (arWeapon.pObject ? arWeapon.pObject->GetDefaultInstanceData() : 0);

        if (pData)
        {
            int iType = pData->cAnimType;
            if (iType >= 5 && iType <= 7)
            {
                // Q14: Retain the animation category check inside the ranged type test.
                switch (iType)
                {
                case -1:
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                    fSpeedMult *= DAT_143728dc0;
                    break;
                }
            }
        }

        float fWeaponSpeed = arWeapon.pInstanceData ? arWeapon.pInstanceData->fSpeed : arWeapon.pObject->fSpeed;
        float fResult = fWeaponSpeed * fSpeedMult;

        if (apActor == TESObjectREFR::pPlayerRefr)
        {
            bool bFlag = pData ? static_cast<bool>(pData->bFlag22) : static_cast<bool>(arWeapon.pObject->bFlag22);
            if (bFlag && DAT_1458e2a30->iMode == 1)
            {
                fResult *= DAT_143726d50;
            }
        }

        fSpeed = fResult;
    }
    return fSpeed;
}
}   // namespace f4m_14065fa90

// @f4 0x14065fbe0
namespace f4m_14065fbe0 {
// CombatFormulas::CalcResistedPercentage: the share of damage that gets through a resistance. With the actor value's
// resistance curve: a power curve of damage over resistance points, clamped to the curve's range; without one, a
// flat percent per resistance point.

class ActorValueInfo;

namespace
{
    // The resistance curve of an actor value.
    struct ResistanceFactors
    {
        ResistanceFactors() : fDamageFactor(0), fDamageBase(0), fResistanceFactor(0), fResistanceBase(0), fReductionExp(0), fMinDamageReduction(0), fMaxDamageReduction(0) {}

        float fDamageFactor;
        float fDamageBase;
        float fResistanceFactor;
        float fResistanceBase;
        float fReductionExp;
        float fMinDamageReduction;
        float fMaxDamageReduction;
    };
}

bool FUN_140662210(const ActorValueInfo& arResistance, ResistanceFactors& arFactors);   // fills the curve, false without one

class CombatFormulas
{
public:
    static float CalcResistedPercentage(const ActorValueInfo& arResistance, float afDamage, float afResistancePoints);
};

// src: PC_PDB_2019 0x14065fbe0
float CombatFormulas::CalcResistedPercentage(const ActorValueInfo& arResistance, float afDamage, float afResistancePoints)
{
    float fResult = 1.0f;
    float fReduction = 0.0f;
    ResistanceFactors kFactors;
    if (afDamage > 0.0f && FUN_140662210(arResistance, kFactors))
    {
        if (afResistancePoints > 0.0f)
        {
            float fDenominator = kFactors.fResistanceFactor * afResistancePoints + kFactors.fResistanceBase;
            if (fDenominator != 0.0f)
                fReduction = powf((kFactors.fDamageFactor * afDamage + kFactors.fDamageBase) / fDenominator, kFactors.fReductionExp);
            if (fReduction >= kFactors.fMaxDamageReduction)
                fReduction = kFactors.fMaxDamageReduction;
            if (fReduction > kFactors.fMinDamageReduction)
                return fReduction;
            return kFactors.fMinDamageReduction;
        }
    }
    else
    {
        float fResistance = afResistancePoints > 0.0f ? afResistancePoints : 0.0f;
        fResistance *= 0.01f;
        if (fResistance > 1.0f)
            fResistance = 1.0f;
        fResult -= fResistance;
    }
    return fResult;
}
}   // namespace f4m_14065fbe0
