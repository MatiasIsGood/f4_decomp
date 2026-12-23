// src/f4staging/f4blk_140650000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include "TESForm.h"
#include <intrin.h>
#include <math.h>

// @f4 0x14065c080
namespace f4m_14065c080 {
extern "C" float FUN_141b12e50(float, float);
extern "C" float DAT_142cb8f90;

extern "C" float FUN_14065c080(float a, float b)
{
    if (a > b) {
        b += DAT_142cb8f90;
    }
    float r = FUN_141b12e50(a, b);
    float orig = r;
    float t = r - DAT_142cb8f90;
    if (t < 0.0f) {
        t = orig;
    }
    return t;
}
}   // namespace f4m_14065c080

// @f4 0x14065c300
namespace f4m_14065c300 {
extern "C" float powf(float, float);
extern SettingT<GameSettingCollection> fSneakPerceptionSkillMin;
extern SettingT<GameSettingCollection> fSneakPerceptionSkillMax;
extern SettingT<GameSettingCollection> fSneakAlertMod;
extern SettingT<GameSettingCollection> fSneakSleepMod;
extern SettingT<GameSettingCollection> fSneakCombatMod;
extern SettingT<GameSettingCollection> fSneakExteriorDistanceMult;
extern SettingT<GameSettingCollection> fDetectEventMaxDistanceMult;
extern SettingT<GameSettingCollection> fSneakMaxDistance;
extern SettingT<GameSettingCollection> fSneakDistanceAttenuationExponent;
extern SettingT<GameSettingCollection> fSneakSoundBaseValue;
extern SettingT<GameSettingCollection> fSneakActionMult;
extern SettingT<GameSettingCollection> fSneakSoundLosMult;
extern SettingT<GameSettingCollection> fSneakSoundsMult;
extern SettingT<GameSettingCollection> fSneakVisualBaseValue;
extern SettingT<GameSettingCollection> fSneakLightExteriorMult;
extern SettingT<GameSettingCollection> fSneakLightMult;
extern SettingT<GameSettingCollection> fDetectionSneakLightMod;
extern SettingT<GameSettingCollection> fSneakSkillMult;
struct DetectionFormulaData {
  int eLOSLocation;
  float fTimeStamp;
  int iAmbush;
  int iTargetRaceSize;
  int iTargetActionSound;
  float fLightLevel;
  float fModifiedLightLevel;
  float fVisualDetectionDistance;
  float fSoundDetectionDistance;
  float fPerception;
  float fBasePerception;
  float fBlindness;
  float fDeafness;
  float fTargetDistance;
  float fTargetAngle;
  float fTargetVerticalAngle;
  float fTargetAgility;
  float fTargetSneakSkill;
  float fTargetBaseStealth;
  float fTargetEquippedWeight;
  float fTargetMovementNoiseMult;
  float fTargetStealth;
  float fTargetVisibility;
  float fVisualDetectionLevel;
  float fSoundDetectionLevel;
  bool bLOS;
  bool b360LOS;
  bool bExterior;
  bool bAlert;
  bool bSleeping;
  bool bNightEye;
  bool bTargetMoving;
  bool bTargetRunning;
  bool bTargetSneaking;
  bool bTargetInvisible;
  bool bTargetInCover;
  bool bTargetObserved;
  bool bCombatTarget;
  bool bFlying;
};
class AiFormulas {
public:
  static void CalculateDetectionEventFormula(DetectionFormulaData &arDetectionData);
};
inline float attenuation(float limit, float distance) {
  float factor = (limit - distance) / limit;
  return powf(factor > 0 ? factor : 0,
              fSneakDistanceAttenuationExponent.uValue.f);
}
inline float interpolate(float minimum, float maximum, float fraction) {
  return minimum + (maximum - minimum) * fraction;
}
// src: PC_PDB_2019 0x14065c300
void AiFormulas::CalculateDetectionEventFormula(DetectionFormulaData &arDetectionData) {
  DetectionFormulaData &detection = arDetectionData;
  detection.fBasePerception = interpolate(fSneakPerceptionSkillMin.uValue.f,
                                          fSneakPerceptionSkillMax.uValue.f,
                                          detection.fPerception * 0.1f);
  float alert = detection.bAlert ? fSneakAlertMod.uValue.f : 0;
  float sleep = detection.bSleeping ? fSneakSleepMod.uValue.f : 0;
  float combat = detection.bAlert && !detection.bCombatTarget
                     ? fSneakCombatMod.uValue.f
                     : 0;
  float perception = (1.0f + alert + sleep + combat) * detection.fBasePerception;
  float exterior = detection.bExterior ? fSneakExteriorDistanceMult.uValue.f : 1.0f;
  float range = detection.fSoundDetectionDistance * fDetectEventMaxDistanceMult.uValue.f;
  range = range < fSneakMaxDistance.uValue.f ? range : fSneakMaxDistance.uValue.f;
  float distance = attenuation(range * exterior, detection.fTargetDistance);
  float action = detection.iTargetActionSound * fSneakActionMult.uValue.f;
  detection.fSoundDetectionLevel = fSneakSoundBaseValue.uValue.f;
  if (detection.fDeafness < 100.0f) {
    float hearing = (100.0f - detection.fDeafness) / 100.0f;
    float los = detection.b360LOS ? 1.0f : fSneakSoundLosMult.uValue.f;
    float sound = los * distance * fSneakSoundsMult.uValue.f * action * hearing;
    detection.fSoundDetectionLevel += sound > 0 ? sound : 0;
  }
  detection.fVisualDetectionLevel = fSneakVisualBaseValue.uValue.f;
  if (detection.bLOS && !detection.bSleeping) {
    float lightMult = detection.bExterior ? fSneakLightExteriorMult.uValue.f
                                          : fSneakLightMult.uValue.f;
    float visibility = detection.fModifiedLightLevel * lightMult + fDetectionSneakLightMod.uValue.f;
    float vision = (100.0f - detection.fBlindness) / 100.0f;
    detection.fVisualDetectionLevel +=
        distance * perception * fSneakSkillMult.uValue.f +
        distance * visibility * vision;
  }
}
}   // namespace f4m_14065c300

// @f4 0x14065c500
namespace f4m_14065c500 {
extern "C" float powf(float, float);
extern SettingT<GameSettingCollection> fSneakAmbushTargetMod;
extern SettingT<GameSettingCollection> fSneakSkillMovementMult;
extern SettingT<GameSettingCollection> fSneakVisualMinDistanceMin;
extern SettingT<GameSettingCollection> fSneakVisualMinDistanceMax;
extern SettingT<GameSettingCollection> fSneakVisualMinAngle;
extern SettingT<GameSettingCollection> fSneakVisualMinValue;
extern SettingT<GameSettingCollection> fSneakAgilitySkillMin;
extern SettingT<GameSettingCollection> fSneakAgilitySkillMax;
extern SettingT<GameSettingCollection> fSneakVisualBaseValue;
extern SettingT<GameSettingCollection> fSneakSoundBaseValue;
extern SettingT<GameSettingCollection> fSneakEquippedWeightBase;
extern SettingT<GameSettingCollection> fSneakEquippedWeightMult;
extern SettingT<GameSettingCollection> fSneakSkillMult;
extern SettingT<GameSettingCollection> fSneakSoundLosMult;
extern SettingT<GameSettingCollection> fSneakRunningMult;
extern SettingT<GameSettingCollection> fSneakLightMult;
extern SettingT<GameSettingCollection> fSneakLightExteriorMult;
extern SettingT<GameSettingCollection> fSneakSoundsMult;
extern SettingT<GameSettingCollection> iLightLevelMax;
extern SettingT<GameSettingCollection> fSneakActionMult;
extern SettingT<GameSettingCollection> fDetectionSneakLightMod;
extern SettingT<GameSettingCollection> fSneakLightMoveMult;
extern SettingT<GameSettingCollection> fSneakLightRunMult;
extern SettingT<GameSettingCollection> fSneakSleepMod;
extern SettingT<GameSettingCollection> fSneakAlertMod;
extern SettingT<GameSettingCollection> fSneakPerceptionSkillMin;
extern SettingT<GameSettingCollection> fSneakPerceptionSkillMax;
extern SettingT<GameSettingCollection> fSneakDistanceAttenuationExponent;
extern SettingT<GameSettingCollection> fSneakStealthBoyMult;
extern SettingT<GameSettingCollection> fSneakSleepBonus;
extern SettingT<GameSettingCollection> fSneakLargeActorDistanceMult;
extern SettingT<GameSettingCollection> fSneakDetectionSizeSmall;
extern SettingT<GameSettingCollection> fSneakDetectionSizeNormal;
extern SettingT<GameSettingCollection> fSneakDetectionSizeLarge;
extern SettingT<GameSettingCollection> fSneakDetectionSizeVeryLarge;
extern SettingT<GameSettingCollection> fSneakCombatMod;
struct DetectionFormulaData {
  int eLOSLocation;
  float fTimeStamp;
  int iAmbush;
  int iTargetRaceSize;
  int iTargetActionSound;
  float fLightLevel;
  float fModifiedLightLevel;
  float fVisualDetectionDistance;
  float fSoundDetectionDistance;
  float fPerception;
  float fBasePerception;
  float fBlindness;
  float fDeafness;
  float fTargetDistance;
  float fTargetAngle;
  float fTargetVerticalAngle;
  float fTargetAgility;
  float fTargetSneakSkill;
  float fTargetBaseStealth;
  float fTargetEquippedWeight;
  float fTargetMovementNoiseMult;
  float fTargetStealth;
  float fTargetVisibility;
  float fVisualDetectionLevel;
  float fSoundDetectionLevel;
  bool bLOS;
  bool b360LOS;
  bool bExterior;
  bool bAlert;
  bool bSleeping;
  bool bNightEye;
  bool bTargetMoving;
  bool bTargetRunning;
  bool bTargetSneaking;
  bool bTargetInvisible;
  bool bTargetInCover;
  bool bTargetObserved;
  bool bCombatTarget;
  bool bFlying;
};
class Actor : public TESForm {};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class BGSObjectInstance {
public:
  TESForm *object;
  TBO_InstanceData *instanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *) throw();
  ~BGSObjectInstance() {
    TBO_InstanceData *p = instanceData;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
};
class BGSEntryPoint {
public:
  enum ENTRY_POINT : int;
  static bool HandleEntryPoint(ENTRY_POINT, Actor *, ...) throw();
};
extern float DAT_1459dba58;
class AiFormulas {
public:
  static void CalculateDetectionFormula(Actor &, Actor &,
                                        DetectionFormulaData &);
};
inline float attenuation(float limit, float distance) {
  float factor = (limit - distance) / limit;
  return powf(factor > 0 ? factor : 0,
              fSneakDistanceAttenuationExponent.uValue.f);
}
inline float interpolate(float minimum, float maximum, float fraction) {
  return minimum + (maximum - minimum) * fraction;
}
// src: PC_PDB_2019 0x14065c500
void AiFormulas::CalculateDetectionFormula(
    Actor &arActor, Actor &arTarget, DetectionFormulaData &arDetectionData) {
  DetectionFormulaData &detection = arDetectionData;
  detection.fBasePerception = interpolate(fSneakPerceptionSkillMin.uValue.f,
                                          fSneakPerceptionSkillMax.uValue.f,
                                          detection.fPerception * 0.1f);
  float alert = detection.bAlert ? fSneakAlertMod.uValue.f : 0;
  float sleep = detection.bSleeping ? fSneakSleepMod.uValue.f : 0;
  float combat = detection.bAlert && !detection.bCombatTarget
                     ? fSneakCombatMod.uValue.f
                     : 0;
  float ambush = detection.iAmbush ? fSneakAmbushTargetMod.uValue.f : 0;
  float perception =
      (1.0f + alert + sleep + combat + ambush) * detection.fBasePerception;
  float stealth =
      detection.bTargetSneaking
          ? (fSneakAgilitySkillMax.uValue.f - fSneakAgilitySkillMin.uValue.f) *
                    detection.fTargetAgility * 0.1f +
                (fSneakAgilitySkillMin.uValue.f + detection.fTargetSneakSkill)
          : 0;
  detection.fTargetBaseStealth = stealth;
  detection.fSoundDetectionLevel = fSneakSoundBaseValue.uValue.f;
  if (detection.fDeafness < 100.0f) {
    float los = detection.b360LOS || detection.iAmbush == 1
                    ? 1.0f
                    : fSneakSoundLosMult.uValue.f;
    float distance = attenuation(detection.fSoundDetectionDistance,
                                 detection.fTargetDistance) *
                     los;
    float movement;
    if (detection.bTargetMoving) {
      float running = detection.bTargetRunning ? fSneakRunningMult.uValue.f : 1;
      float noise = detection.fTargetMovementNoiseMult < 0
                        ? 0
                        : detection.fTargetMovementNoiseMult;
      movement = (fSneakEquippedWeightBase.uValue.f +
                  fSneakEquippedWeightMult.uValue.f *
                      detection.fTargetEquippedWeight) *
                 noise * running;
    } else
      movement = 0;
    float action = detection.iTargetActionSound * fSneakActionMult.uValue.f;
    float hearing = (100.0f - detection.fDeafness) / 100.0f;
    float detected = distance * perception;
    float sound = ((1.0f + detection.iAmbush) * detected - stealth) *
                      fSneakSkillMovementMult.uValue.f +
                  movement;
    sound = sound > 0 ? sound : 0;
    float sleeping = detection.bSleeping ? fSneakSleepBonus.uValue.f : 0;
    float audible = sound + action;
    audible *= distance * fSneakSoundsMult.uValue.f;
    audible *= sleeping + 1;
    audible *= hearing;
    detection.fSoundDetectionLevel += audible;
  }
  detection.fVisualDetectionLevel = fSneakVisualBaseValue.uValue.f;
  if (detection.bLOS && !detection.bSleeping) {
    float distance = attenuation(detection.fVisualDetectionDistance,
                                 detection.fTargetDistance);
    float ftargetMovementOffset =
        (detection.bTargetMoving ? fSneakLightMoveMult.uValue.f : 0) +
        (detection.bTargetRunning ? fSneakLightRunMult.uValue.f : 0);
    BGSObjectInstance actorInstance(&arActor, 0);
    BGSEntryPoint::HandleEntryPoint(static_cast<BGSEntryPoint::ENTRY_POINT>(48),
                                    &arTarget, &actorInstance,
                                    &ftargetMovementOffset);
    float movement = 1.0f + ftargetMovementOffset;
    float lightMult = detection.bExterior ? fSneakLightExteriorMult.uValue.f
                                          : fSneakLightMult.uValue.f;
    float light = detection.fModifiedLightLevel;
    float visibility = light * lightMult + fDetectionSneakLightMod.uValue.f;
    float vision = (100.0f - detection.fBlindness) * 0.01f;
    float size = 1;
    switch (detection.iTargetRaceSize) {
    case 0:
      size = fSneakDetectionSizeSmall.uValue.f;
      break;
    case 1:
      size = fSneakDetectionSizeNormal.uValue.f;
      break;
    case 2:
      size = fSneakDetectionSizeLarge.uValue.f;
      break;
    case 3:
      size = fSneakDetectionSizeVeryLarge.uValue.f;
      break;
    }
    float sizeFactor = fSneakLargeActorDistanceMult.uValue.f * size;
    float invisible =
        detection.bTargetInvisible ? fSneakStealthBoyMult.uValue.f : 1;
    float sight =
        movement * distance * visibility * vision * invisible * sizeFactor;
    float maxLight = static_cast<float>(iLightLevelMax.uValue.i);
    float darkness = (maxLight - light) / maxLight;
    detection.fTargetStealth = (darkness > 0 ? darkness : 0) *
                               detection.fTargetBaseStealth *
                               fSneakSkillMult.uValue.f;
    detection.fVisualDetectionLevel +=
        (distance * perception * fSneakSkillMult.uValue.f -
         detection.fTargetStealth) +
        sight;
    if (!detection.bTargetInvisible &&
        detection.fVisualDetectionLevel < fSneakVisualMinValue.uValue.f &&
        detection.fTargetDistance > 0 &&
        detection.fTargetDistance < fSneakVisualMinDistanceMax.uValue.f &&
        detection.fTargetAngle <
            fSneakVisualMinAngle.uValue.f * DAT_1459dba58) {
      float amount =
          (detection.fTargetDistance - fSneakVisualMinDistanceMax.uValue.f) /
          (fSneakVisualMinDistanceMin.uValue.f -
           fSneakVisualMinDistanceMax.uValue.f);
      float positive = amount > 0 ? amount : 0;
      float clamped = positive < 1 ? positive : 1;
      detection.fVisualDetectionLevel +=
          (fSneakVisualMinValue.uValue.f - detection.fVisualDetectionLevel) *
          clamped;
    }
  }
}
}   // namespace f4m_14065c500

// @f4 0x14065ca10
namespace f4m_14065ca10 {
extern float DAT_1437195f0;
extern float DAT_142c48d60;
extern float DAT_1437198f0;
extern float DAT_142c4b1f4;

struct ValueRange {
    uint32_t pad00;
    uint32_t pad04;
    uint32_t pad08;
    uint32_t pad0c;
    uint32_t pad10;
    uint32_t pad14;
    uint32_t pad18;
    float maxValue;
    uint32_t pad20;
    uint32_t pad24;
    uint32_t pad28;
    uint32_t pad2c;
    uint32_t pad30;
    float minValue;
    uint32_t pad38;
    uint32_t pad3c;
    uint32_t pad40;
    uint32_t pad44;
    uint32_t pad48;
    uint32_t pad4c;
    uint32_t pad50;
    float rangeStart;
    uint32_t pad58;
    float rangeEnd;
};

float FUN_14065ca10(ValueRange* self, float value)
{
    float threshold = DAT_1437195f0;
    float rangeEnd = self->rangeEnd;
    if (rangeEnd > threshold) {
        float rangeStart = self->rangeStart;
        float adjusted = (value - threshold) + rangeStart;
        if (adjusted > 0.0f) {
            float maxValue = self->maxValue;
            float ratio = adjusted / ((rangeEnd - threshold) + rangeStart);
            float exponent = DAT_142c48d60 / DAT_1437198f0;
            float scaled = (float)powf(ratio, exponent);
            float result = maxValue - (scaled * (maxValue - self->minValue));
            if (result < maxValue) {
                return result;
            }
            return maxValue;
        }
        return self->maxValue;
    }
    return DAT_142c4b1f4;
}
}   // namespace f4m_14065ca10

// @f4 0x14065cac0
namespace f4m_14065cac0 {
extern float DAT_143719608;
extern float DAT_142c48d60;
extern float DAT_1437198f0;
extern float DAT_142c4b1f4;

extern "C" float powf(float x, float y);

struct DetectionFormulaData {
    uint8_t unk00[0x20];
    float fSoundDetectionDistance;
    uint8_t unk24[0x10];
    float fSoundDetectionLevel;
    uint8_t unk38[0x28];
    float fDeafness;
};

class AiFormulas {
public:
    static float CalculateSoundDetectionRange(DetectionFormulaData const& arDetectionData, float afDesiredDetectionLevel);
};

// src: PC_PDB_2019 0x14065cac0
float AiFormulas::CalculateSoundDetectionRange(DetectionFormulaData const& arDetectionData, float afDesiredDetectionLevel)
{
    float soundLevel = arDetectionData.fDeafness;
    float threshold = DAT_143719608;

    if (soundLevel > threshold)
    {
        float desired = afDesiredDetectionLevel - threshold;

        if (desired > 0.0f)
        {
            float range = soundLevel - threshold;
            float exponent = DAT_142c48d60 / DAT_1437198f0;
            float base = arDetectionData.fSoundDetectionDistance;
            float ratio = desired / range;
            float factor = powf(ratio, exponent);
            float difference = base - arDetectionData.fSoundDetectionLevel;
            float result = base - factor * difference;

            if (result < base)
                return result;

            return base;
        }

        return arDetectionData.fSoundDetectionDistance;
    }

    return DAT_142c4b1f4;
}
}   // namespace f4m_14065cac0
