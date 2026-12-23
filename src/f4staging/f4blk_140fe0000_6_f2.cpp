// src/f4staging/f4blk_140fe0000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <immintrin.h>

// @f4 0x140fe6840
namespace f4m_140fe6840 {
extern const __m128 DAT_142c4a520;
struct NiPoint3A {
  __m128 value;
  float Distance(const NiPoint3A &other) const {
    __m128 d = _mm_sub_ps(value, other.value), prod = _mm_mul_ps(d, d);
    __m128 zx = _mm_shuffle_ps(prod, prod, 0x66);
    prod = _mm_add_ss(prod, zx);
    zx = _mm_shuffle_ps(zx, zx, 0x55);
    __m128 sum = _mm_add_ss(prod, zx);
    __m128 len = _mm_sqrt_ps(_mm_shuffle_ps(sum, sum, 0));
    __m128 inf = DAT_142c4a520;
    return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(inf, len), len));
  }
};
class TESObjectREFR {
public:
  char referenceState[0xd0];
  NiPoint3A position;
};
class TESRace {
public:
  char raceData[0x1ac];
  unsigned eSize;
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x338];
  TESRace *pRace;
};
class TESObjectWEAP {
public:
  char weaponData[0x2cf];
  signed char eType;
};
class BGSEquipIndex {
public:
  unsigned index;
};
extern BGSEquipIndex DAT_1436e000c;
extern float DAT_1437b3378, DAT_1437b3300, DAT_1437b3318, DAT_1437b3330,
    DAT_1437b3348, DAT_1437b3360;
extern bool FUN_140dfeab0(Actor *self, class Actor *apTarget);
extern unsigned short FUN_140d79e90(Actor const *self);
extern float FUN_140d7a290(Actor const *self);
extern bool FUN_14037f2a0(class TESObjectREFR const &arRef);
extern bool FUN_1400243e0(Actor const *self);
extern int FUN_140daa580(Actor *self, class Actor *apTarget, int aePriority);
extern bool FUN_140dff960(Actor const *self, class Actor *apActor);
extern bool FUN_140e00a20(Actor const *self, class BGSEquipIndex aEquipIndex);
extern float FUN_1406606a0(float afMin, float afMax);
static inline bool Healthy(Actor *actor, float threshold) {
  return FUN_140d7a290(actor) * 100.f >= threshold;
}
class VATS {
protected:
  bool DoVATSRangedKillCamera(Actor *, Actor *, TESObjectWEAP *);
};
// src: PC_PDB_2019 0x140fe6840
bool VATS::DoVATSRangedKillCamera(Actor *apAttacker, Actor *apTarget,
                                  TESObjectWEAP *apWeapon) {
  if (!apAttacker || !apTarget)
    return false;
  float distance = apAttacker->position.Distance(apTarget->position);
  if (distance < DAT_1437b3378 && !FUN_140dfeab0(apTarget, apAttacker) &&
      FUN_140d79e90(apAttacker) >= FUN_140d79e90(apTarget) &&
      Healthy(apAttacker, DAT_1437b3300) &&
      !(apTarget->pRace && apTarget->pRace->eSize >= 2 &&
        apTarget->pRace->eSize <= 3) &&
      !FUN_14037f2a0(*apTarget)) {
    int type = apWeapon ? apWeapon->eType : 0;
    bool sneak = FUN_1400243e0(apAttacker) && type == 7 &&
                 FUN_140daa580(apTarget, apAttacker, 3) <= 0;
    bool attacking = FUN_140dff960(apTarget, apAttacker) &&
                     FUN_140e00a20(apTarget, DAT_1436e000c);
    float bonus = sneak ? DAT_1437b3318 : (!attacking ? DAT_1437b3330 : 0.f);
    float multiplier = DAT_1437b3348;
    if (FUN_140d79e90(apTarget) < FUN_140d79e90(apAttacker) * multiplier)
      bonus += DAT_1437b3330;
    float roll = FUN_1406606a0(0.f, 100.f);
    float percent = distance / (DAT_1437b3378 * .01f);
    if (roll > (DAT_1437b3360 > percent ? DAT_1437b3360 : percent) - bonus)
      return false;
  }
  return true;
}
}   // namespace f4m_140fe6840
