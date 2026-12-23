// src/f4staging/f4blk_140bc0000_4_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140bc4c60
namespace f4m_140bc4c60 {
class TESForm {};
class MagicItem : public TESForm {};
class EffectSetting {
public:
  char formData[112];
  unsigned iFlags;
  char effectData[84];
  float fTaperDuration;
  unsigned deliveryData, eArchetype;
  void *pPrimaryAV;
  bool Flag(unsigned n) const { return ((iFlags >> n) & 1) != 0; }
};
class EffectItem {
public:
  char effectData[16];
  EffectSetting *pEffectSetting;
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class BGSObjectInstance {
public:
  TESForm *object;
  TBO_InstanceData *instanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
  ~BGSObjectInstance() {
    TBO_InstanceData *held = instanceData;
    if (held && !_InterlockedDecrement(&held->refCount))
      delete held;
  }
};
class MagicTarget {
public:
  struct Methods {
    void *prior[8];
    float (*GetEffectMultiplier)(MagicTarget *, MagicItem *, EffectItem *,
                                 void *);
  } *methods;
};
class Actor : public TESForm {
public:
  char referenceState[272];
  MagicTarget magicTarget;
};
class PlayerCharacter : public Actor {};
extern PlayerCharacter *DAT_145aa4388;
class ActorValue {
public:
  char values[464];
  void *pRADS;
};
extern float FUN_14006d1d0(const EffectItem *);
extern int FUN_14006d290(const EffectItem *);
extern bool FUN_140560d00(int, Actor *, ...);
extern bool FUN_14006d2f0(EffectItem *);
extern int FUN_140eb06b0(const PlayerCharacter *);
extern void FUN_140664d40(int, bool, float &, float &);
extern ActorValue &FUN_14006b1f0();
enum EffectEntryPoint {
  ModifyMagnitude = 29,
  ModifyDuration = 30,
  ModifySpellMagnitude = 41,
  ModifySpellDuration = 42
};
namespace nsStatsMenuUtils {
// src: PC_PDB_2019 0x140bc4c60
void GetEffectDisplayInfo(MagicItem *apEffectSource, EffectItem *apEffectInfo,
                          float &arMagnitude, float &arDuration) {
  if (apEffectSource && apEffectInfo) {
    arMagnitude = FUN_14006d1d0(apEffectInfo);
    BGSObjectInstance spellInstance(apEffectSource, 0),
        targetInstance(DAT_145aa4388, 0);
    EffectSetting *setting = apEffectInfo->pEffectSetting;
    float taper = !(setting->iFlags & 0x600) ? setting->fTaperDuration : 0.0f;
    arDuration = FUN_14006d290(apEffectInfo) + taper;
    MagicTarget *target = &DAT_145aa4388->magicTarget;
    float factor = target->methods->GetEffectMultiplier(target, apEffectSource,
                                                        apEffectInfo, 0);
    bool noDuration = arDuration == 0 || apEffectInfo->pEffectSetting->Flag(9);
    if (!noDuration) {
      FUN_140560d00(ModifyDuration, DAT_145aa4388, &spellInstance,
                    &targetInstance, &arDuration);
      FUN_140560d00(ModifySpellDuration, DAT_145aa4388, &spellInstance,
                    &arDuration);
    }
    FUN_140560d00(ModifyMagnitude, DAT_145aa4388, &spellInstance,
                  &targetInstance, &arMagnitude);
    FUN_140560d00(ModifySpellMagnitude, DAT_145aa4388, &spellInstance,
                  &arMagnitude);
    if (apEffectInfo->pEffectSetting->Flag(19) ||
        apEffectInfo->pEffectSetting->Flag(20)) {
      float magnitudeMult = 1.0f, durationMult = 1.0f;
      PlayerCharacter *player = DAT_145aa4388;
      FUN_140664d40(FUN_140eb06b0(player), FUN_14006d2f0(apEffectInfo),
                    magnitudeMult, durationMult);
      if (apEffectInfo->pEffectSetting->Flag(19))
        arMagnitude *= magnitudeMult;
      if (apEffectInfo->pEffectSetting->Flag(20))
        arDuration *= durationMult;
    }
    arMagnitude *= factor;
    arDuration *= factor;
    if (apEffectInfo->pEffectSetting->eArchetype == 31)
      arMagnitude = noDuration ? arMagnitude : arMagnitude * arDuration;
    if (apEffectInfo->pEffectSetting->Flag(2))
      arMagnitude = -arMagnitude;
    void *primary = apEffectInfo->pEffectSetting->pPrimaryAV;
    if (FUN_14006b1f0().pRADS == primary)
      arMagnitude = -arMagnitude;
  }
}
} // namespace nsStatsMenuUtils
}   // namespace f4m_140bc4c60
