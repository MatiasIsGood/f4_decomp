// src/f4staging/f4blk_1401f0000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <math.h>

// @f4 0x1401fc140
namespace f4m_1401fc140 {
struct BGSKeyword;
struct ActorValue;

extern unsigned __int64 DAT_1458df800;  // CanBePowered
extern unsigned __int64 DAT_1458df838;  // CanBePoweredAV
extern unsigned __int64 DAT_1458df8e0;  // PowerConnectionKeyword

// src: PDB 1.10.155 BSTSingletonImplicit<ActorValue>::QInstance
ActorValue* FUN_14006b1f0();

struct ActorValue  // src: PDB 1.10.155
{
    unsigned char pad0[0x348];
    ActorValue* pPOWER_RADIATION;
    unsigned char pad1[0x3F8 - 0x350];
    ActorValue* pWORKSHOP_SNAP_TRANSMITS_POWER;
    ActorValue* pWORKSHOP_POWER_CONNECTION;
};

struct IKeywordFormBase  // src: PDB 1.10.155
{
    virtual void slot0();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, void* apArgument);  // src: PDB 1.10.155
};

struct ActorValueOwner  // src: PDB 1.10.155
{
    virtual void slot0();
    virtual float GetActorValue(const ActorValue* apValue);  // src: PDB 1.10.155
    virtual void slot2();
    virtual float GetBaseActorValue(const ActorValue* apValue);  // src: PDB 1.10.155
};

struct TESObjectREFR  // src: PDB 1.10.155
{
    unsigned char pad[0x50];
    IKeywordFormBase keywordForm;
    ActorValueOwner actorValueOwner;
};

// PowerUtils::ItemIsPowerReceiver  // src: PDB 1.10.155
bool __fastcall FUN_1401fc140(TESObjectREFR* arRefr)
{
    IKeywordFormBase* keywords = &arRefr->keywordForm;

    if (keywords->HasKeyword(reinterpret_cast<BGSKeyword*>(DAT_1458df800), nullptr)
        || (DAT_1458df838 != 0
            && arRefr->actorValueOwner.GetActorValue(
                   reinterpret_cast<ActorValue*>(DAT_1458df838)) != 0.0f))
    {
        ActorValue* powerValues = FUN_14006b1f0();
        if (arRefr->actorValueOwner.GetActorValue(powerValues->pWORKSHOP_POWER_CONNECTION) == 0.0f
            && !keywords->HasKeyword(reinterpret_cast<BGSKeyword*>(DAT_1458df8e0), nullptr))
        {
            ActorValue* radiationValues = FUN_14006b1f0();
            if (arRefr->actorValueOwner.GetBaseActorValue(radiationValues->pPOWER_RADIATION) <= 0.0f)
            {
                ActorValue* transmitValues = FUN_14006b1f0();
                if (arRefr->actorValueOwner.GetActorValue(
                        transmitValues->pWORKSHOP_SNAP_TRANSMITS_POWER) == 0.0f)
                {
                    return true;
                }
            }
        }
    }
    return false;
}
}   // namespace f4m_1401fc140

// @f4 0x1401fc320
namespace f4m_1401fc320 {
extern void *FUN_14006b1f0();

// src: reasoned test of a virtual scalar for the active registry property.
bool HasNonzeroRegistryScalar(void *object) {
  void *registry = FUN_14006b1f0();
  void *property = *reinterpret_cast<void **>(
      static_cast<uint8_t *>(registry) + 0x3F8);
  void *component = static_cast<uint8_t *>(object) + 0x58;
  typedef float (*Query)(void *, void *);
  float value = (*static_cast<Query **>(component))[1](component, property);
  if (value != 0.0f)
    return true;
  return false;
}
}   // namespace f4m_1401fc320

// @f4 0x1401fc400
namespace f4m_1401fc400 {
// src: reasoned name unknown; kept as the placeholder.

class TBO_InstanceData;
class TESObjectREFR;
class TESObjectWEAP;
class BGSConstructibleObject : public TESForm {};

class TESValueForm {
public:
    static int GetFormValue(const TESForm* apForm, const TBO_InstanceData* apInstance);
};

class Actor {
public:
    void RewardExperience(float afAmount, bool abDirect, TESObjectREFR* apSource, TESObjectWEAP* apWeapon);
};

extern Actor* DAT_145aa4388;
extern float DAT_1436dbc00;
extern float DAT_1436dbc18;
extern float DAT_1436dbc30;

// Gives the player experience for building a workshop object, scaled by its value and capped.
void FUN_1401fc400(BGSConstructibleObject& arObject)
{
    float fMult = DAT_1436dbc00;
    float fBase = DAT_1436dbc18;
    float fExperience = floorf((float)TESValueForm::GetFormValue(&arObject, 0) * fMult + fBase);
    float fReward = 0.0f;
    if (fExperience >= 0.0f)
        fReward = fExperience;
    float fCap = DAT_1436dbc30;
    if (fReward >= fCap)
        fReward = fCap;
    DAT_145aa4388->RewardExperience(fReward, false, 0, 0);
}
}   // namespace f4m_1401fc400
