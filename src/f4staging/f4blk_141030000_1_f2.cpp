// src/f4staging/f4blk_141030000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include <float.h>
#include <intrin.h>
#include <math.h>

// @f4 0x141031060
namespace f4m_141031060 {
class BGSWorldLocation {
public:
  float pos[3];
  void *world;
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    long remaining = _InterlockedDecrement(&references);
    if ((remaining & 0x3ff) == 0)
      DeleteThis();
  }
};
class TESObjectREFR {
public:
  BGSWorldLocation GetWorldLocation() const throw();
  char form[0x20];
  BSHandleRefObject handleRef;
};
class Actor : public TESObjectREFR {};
struct SingleActor {
  Actor *ptr;
};
struct ActorHandle {
  unsigned id;
  ActorHandle &operator=(const ActorHandle &rhs) {
    id = rhs.id;
    return *this;
  }
};
extern bool FUN_140023740(ActorHandle &, Actor *&) throw();
struct CombatActorPtr {
  Actor *actor;
  explicit CombatActorPtr(Actor *value) : actor(value) {}
  ~CombatActorPtr() {
    if (actor)
      actor->handleRef.release();
  }
};
struct ResolvedActor {
  Actor *reference;
  Actor *actor;
  ResolvedActor(ActorHandle h) : reference(0) {
    FUN_140023740(h, reference);
    actor = reference;
  }
};
class DetectionLevels {
public:
  short sVisualLevel, sSoundLevel;
  static short MaxLevel(short a, short b) { return a > b ? a : b; }
  short Highest() const { return MaxLevel(sVisualLevel, sSoundLevel); }
  DetectionLevels &operator=(const DetectionLevels &rhs) {
    sVisualLevel = rhs.sVisualLevel;
    sSoundLevel = rhs.sSoundLevel;
    return *this;
  }
  DetectionLevels(short level = -1000)
      : sVisualLevel(level), sSoundLevel(level) {}
};
struct CombatFlags {
  unsigned bits;
  bool has(unsigned bit) const { return (bits >> bit) & 1; }
  void clear(unsigned f) { bits &= ~f; }
  void set(unsigned f) { bits |= f; }
};
struct CombatActor {
  ActorHandle hActor;
  float fWeightedDPS, fCombatStrength;
  CombatFlags Flags;
  void setFlag(unsigned flag, bool on) {
    if (on)
      Flags.set(flag);
    else
      Flags.clear(flag);
  }
};

class CombatTarget : public CombatActor {
public:
  DetectionLevels DetectionLevel;
  float fStealthPoints;
  BGSWorldLocation LastKnownLocation, LastDetectedLocation, LastSeenLocation,
      LastVisibleLocation, LastAttackLocation, LastDetectedEventLocation;
  float fLastSeenTimeStamp, fLastDetectedTimeStamp, fLastKnownTimeStamp,
      fLastAttackTimeStamp, fLastDetectedEventTimeStamp, fSuspectedTimeStamp,
      fLostTimeStamp;
  ActorHandle hDetectingMember;
  unsigned short usAttackerCount;
};
template <class T> struct CombatArray : BSTArrayHeapAllocator, BSTArrayBase {
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};
extern float DAT_145ac7a08;
struct AITimer {
  float start, duration;
  float Elapsed() const { return DAT_145ac7a08 - start; }
  bool IsExpired() const { return Elapsed() >= duration; }
  bool IsSet() const { return duration > -FLT_MAX; }
};
class CombatGroup {
  unsigned uiGroupID, uiGroupNum;
  CombatArray<CombatTarget> TargetArray;
  char membersAndTimers[80];
  AITimer StealthPointUpdateTimer;
  char searchState[104];
  CombatArray<class CombatSearchLocation> SearchLocations;

public:
  Actor *FindClosestMemberToLocation(const BGSWorldLocation &, Actor *,
                                     float) const throw();
private:
  void UpdateStealthPoints();
};
extern float DAT_145ac7a08;
extern float FUN_14065c160(Actor *, Actor *) throw();
extern __declspec(noalias) unsigned FUN_141034950(void *, unsigned &, unsigned,
                              CombatTarget ***) throw();
template <class T> static inline T Max(T a, T b) { return a > b ? a : b; }
template <class T> static inline T Min(T a, T b) { return a < b ? a : b; }
extern SettingT<GameSettingCollection> fCombatStealthPointMax;
extern SettingT<GameSettingCollection>
    fCombatStealthPointRegenAttackedDelayTime;
extern SettingT<GameSettingCollection>
    fCombatStealthPointRegenDetectedEventDelayTime;
extern SettingT<GameSettingCollection> fCombatStealthPointRegenAlertDelayTime;
extern SettingT<GameSettingCollection> fCombatStealthPointRegenLostDelayTime;
extern SettingT<GameSettingCollection>
    fCombatStealthPointRegenSearchLocationDelayTime;
extern SettingT<GameSettingCollection> fCombatStealthPointDrainVisualMult;
extern SettingT<GameSettingCollection> fCombatStealthPointDrainSoundMult;
extern SettingT<GameSettingCollection> fCombatStealthPointRegenAlertMult;
extern SettingT<GameSettingCollection> fCombatStealthPointRegenHostileMult;
extern SettingT<GameSettingCollection> fCombatStealthPointRegenLostMult;
extern SettingT<GameSettingCollection> fCombatStealthPointRegenMin;
extern SettingT<GameSettingCollection> fCombatStealthPointSoundThreshold;
extern SettingT<GameSettingCollection>
    fCombatStealthPointLOSSoundValueThreshold;
// src: PC_PDB_2019 0x141031060
void CombatGroup::UpdateStealthPoints() {
  if (!StealthPointUpdateTimer.IsExpired())
    return;
  float elapsed = StealthPointUpdateTimer.IsSet()
                      ? StealthPointUpdateTimer.Elapsed()
                      : 0.1f;
  unsigned count = TargetArray.size;
  for (unsigned i = 0; i < count; ++i) {
    CombatTarget *pcombatTarget = &TargetArray[i];
    if (pcombatTarget->DetectionLevel.Highest() >= 0 &&
        pcombatTarget->fStealthPoints > 0) {
      const short visual = pcombatTarget->DetectionLevel.sVisualLevel;
      float floor =
          visual > 0 || (pcombatTarget->Flags.has(19) &&
                         pcombatTarget->DetectionLevel.sSoundLevel >=
                             fCombatStealthPointLOSSoundValueThreshold.uValue.f)
              ? 0.0f
              : fCombatStealthPointSoundThreshold.uValue.f;
      float drain = Max(visual * fCombatStealthPointDrainVisualMult.uValue.f,
                        pcombatTarget->DetectionLevel.sSoundLevel *
                            fCombatStealthPointDrainSoundMult.uValue.f);
      floor = Min(floor, pcombatTarget->fStealthPoints);
      pcombatTarget->fStealthPoints =
          Max(pcombatTarget->fStealthPoints - drain * elapsed, floor);
    } else if (pcombatTarget->Flags.has(17) &&
               pcombatTarget->fStealthPoints <
                   fCombatStealthPointMax.uValue.f) {
      CombatActorPtr sptarget(ResolvedActor(pcombatTarget->hActor).actor);
      Actor *targetActor = sptarget.actor;
      Actor *member = targetActor
                          ? FindClosestMemberToLocation(
                                targetActor->GetWorldLocation(), 0, 1000000.0f)
                          : 0;
      float attenuation = member ? FUN_14065c160(targetActor, member) : 0.0f;
      CombatTarget &target = *pcombatTarget;
      const float detected = target.fLastDetectedTimeStamp;
      float factor = detected != -FLT_MAX
                         ? fCombatStealthPointRegenLostMult.uValue.f
                     : target.fLastAttackTimeStamp != -FLT_MAX
                         ? fCombatStealthPointRegenHostileMult.uValue.f
                         : fCombatStealthPointRegenAlertMult.uValue.f;
      float rate = Max((1.0f - attenuation) * factor,
                       fCombatStealthPointRegenMin.uValue.f);
      float maximum = fCombatStealthPointMax.uValue.f;
      float current = target.fStealthPoints;
      float deficit = maximum - current;
      float regenTime = maximum / rate;
      unsigned index = 0;
      CombatTarget **targetLocation = &pcombatTarget;
      bool searching =
          FUN_141034950(&SearchLocations, index, 0, &targetLocation) != ~0u;
      float delay = detected != -FLT_MAX
                        ? fCombatStealthPointRegenLostDelayTime.uValue.f
                        : fCombatStealthPointRegenAlertDelayTime.uValue.f;
      float known = delay - Min(DAT_145ac7a08 - target.fLostTimeStamp,
                                DAT_145ac7a08 - target.fLastKnownTimeStamp);
      float attack = fCombatStealthPointRegenAttackedDelayTime.uValue.f -
                     (DAT_145ac7a08 - target.fLastAttackTimeStamp);
      float event = fCombatStealthPointRegenDetectedEventDelayTime.uValue.f -
                    (DAT_145ac7a08 - target.fLastDetectedEventTimeStamp);
      if (!(known > attack && known > event))
        delay = event > attack
                    ? fCombatStealthPointRegenDetectedEventDelayTime.uValue.f
                    : fCombatStealthPointRegenAttackedDelayTime.uValue.f;
      float age = delay - Max(Max(known, attack), event);
      float totalDelay =
          (searching ? fCombatStealthPointRegenSearchLocationDelayTime.uValue.f
                     : 0.0f) +
          delay;
      if (age < totalDelay + regenTime) {
        float b = (totalDelay - age) * rate + deficit;
        rate =
            Max((sqrtf(4.0f * age * rate * deficit + b * b) - b) / (age * 2.0f),
                0.0f);
      }
      target.fStealthPoints = Min(current + rate * elapsed, maximum);
    }
  }
  StealthPointUpdateTimer.start = DAT_145ac7a08;
  StealthPointUpdateTimer.duration = 0.1f;
}
}   // namespace f4m_141031060
