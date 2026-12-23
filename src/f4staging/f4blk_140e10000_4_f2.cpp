// src/f4staging/f4blk_140e10000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x140e140f0
namespace f4m_140e140f0 {
class ActorValueInfo;
class ActorValue {
public:
  ActorValueInfo *pABSORB_CHANCE, *pACTION_POINTS;
  char values[0xd8 - 16];
  ActorValueInfo *pHEALTH;
  char limbValues[0x1c8 - 0xe0];
  ActorValueInfo *pRAD_HEALTH_MAX, *pFatigue, *pFATIGUE_AP_MAX;
  char resistance[0x270 - 0x1e0];
  ActorValueInfo *pWARD_POWER;
};
extern ActorValue &FUN_14006b1f0();
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetValue(const ActorValueInfo &) const;
  virtual float GetPermanentValue(const ActorValueInfo &) const;
  virtual void SetBase();
  virtual void Modify();
  virtual void Restore();
  virtual void Set();
  virtual float GetModifier(unsigned, const ActorValueInfo &) const;
};
class Actor;
extern bool FUN_140d71fa0(const Actor *, bool);

class EffectSetting {
public:
  char form[0x70];
  unsigned flags;
  char effectFields[0xd8 - 0x74];
  ActorValueInfo *pPrimaryAV;
  bool flag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
class EffectItem {
public:
  char data[16];
  EffectSetting *pEffectSetting;
};
class MagicItem {
public:
  char form[0x98];
  EffectItem **effects;
  unsigned long long capacity;
  unsigned size;
  EffectItem *get(unsigned i) { return i < size ? effects[i] : 0; }
};
class MagicTarget {
public:
  struct Methods {
    void *methods[8];
    float (*effectiveness)(MagicTarget *, MagicItem *, EffectItem *, void *);
  };
  Methods *methods;
};
class Actor {
public:
  struct Methods {
    void *actorMethods[192];
    bool (*isDead)(Actor *, bool);
  };
  Methods *methods;
  char form[0x58 - 8];
  ActorValueOwner values;
  char referenceData[0xd0 - 0x60];
  __m128 location;
  char actorData[0x110 - 0xe0];
  MagicTarget magicTarget;
  float distanceSquared(const Actor *other) const {
    __m128 v = _mm_sub_ps(location, other->location);
    v = _mm_mul_ps(v, v);
    __m128 yz = _mm_shuffle_ps(v, v, 0x99);
    v = _mm_add_ss(v, yz);
    yz = _mm_shuffle_ps(yz, yz, 0x55);
    v = _mm_add_ss(v, yz);
    return _mm_cvtss_f32(v);
  }
  bool WouldSpellKill(Actor *, MagicItem *, bool, float &, float &, bool);
};
extern bool FUN_140d71fd0(const Actor *, Actor *);
extern float FUN_140078da0(const MagicItem *, Actor *);
extern float FUN_140666120(ActorValueOwner *, float);
extern bool FUN_140070090(EffectSetting *, Actor *, Actor *);
extern int FUN_14006d230(const EffectItem *);
extern float FUN_14006d1d0(const EffectItem *);
extern int FUN_14006d290(const EffectItem *);
extern float DAT_14372d328;
// src: PC_PDB_2019 0x140e140f0
bool Actor::WouldSpellKill(Actor *apCaster, MagicItem *apSpell, bool abDualCast,
                           float &arfWhen, float &arfDamage,
                           bool abIncludeArea) {
  if (!apSpell || FUN_140d71fa0(this, false) || !FUN_140d71fd0(this, apCaster))
    return false;
  bool dead = methods->isDead(this, false);
  arfWhen = 0;
  arfDamage = 0;
  float damage = 0, total = 0, longest = 0;
  float dual = abDualCast ? FUN_140666120(apCaster ? &apCaster->values : 0,
                                          FUN_140078da0(apSpell, apCaster))
                          : 1.0f;
  for (unsigned i = 0; i < apSpell->size; ++i) {
    EffectItem *effect = apSpell->get(i);
    EffectSetting *setting = effect->pEffectSetting;
    if (!setting->flag(2))
      continue;
    ActorValueInfo *associated = setting->pPrimaryAV;
    if (FUN_14006b1f0().pHEALTH != associated ||
        !FUN_140070090(effect->pEffectSetting, this, apCaster))
      continue;
    float magnitude = 0;
    if (abIncludeArea && FUN_14006d230(effect) > 0) {
      float unit = DAT_14372d328;
      float radius = unit * FUN_14006d230(effect);
      if (apCaster->distanceSquared(this) <= radius * radius)
        magnitude = FUN_14006d1d0(effect);
    } else
      magnitude = FUN_14006d1d0(effect);
    float duration = float(FUN_14006d290(effect));
    if (abDualCast) {
      if (effect->pEffectSetting->flag(22))
        duration *= dual;
      if (effect->pEffectSetting->flag(21))
        magnitude *= dual;
    }
    magnitude *=
        magicTarget.methods->effectiveness(&magicTarget, apSpell, effect, 0);
    damage += magnitude;
    if (duration > 0) {
      total += duration * magnitude;
      if (duration > longest)
        longest = duration;
    }
  }
  ActorValueInfo *hpInfo = FUN_14006b1f0().pHEALTH;
  float hp = values.GetValue(*hpInfo);
  ActorValueInfo *wardInfo = FUN_14006b1f0().pWARD_POWER;
  float ward = values.GetValue(*wardInfo);
  if (ward > 0) {
    damage -= ward;
    total -= ward;
  }
  arfDamage = damage;
  if (hp - damage <= 0) {
    dead = true;
  } else if (hp - total <= 0) {
    arfWhen = longest;
    dead = true;
    arfDamage += total;
  }
  return dead;
}
}   // namespace f4m_140e140f0

// @f4 0x140e147e0
namespace f4m_140e147e0 {
class ProcessLists;
class AIProcess;
class Actor;

extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContextScope {
    unsigned previous;
    MemoryContextScope(unsigned id) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
    ~MemoryContextScope() throw() { DAT_146a8c9c0 = previous; }
};

class ActorMagicCaster {
public:
    virtual ~ActorMagicCaster();
    virtual void Update(float afDelta);
    void DoUpdate(float afDelta) throw() { Update(afDelta); }
};
class MagicTarget {
public:
    void *vtable;
};

extern ProcessLists *DAT_1458cee98;
extern float DAT_142c56178;

extern float FUN_140f093c0(ProcessLists *self) throw();
extern void FUN_140e07830(Actor *self, float afDelta) throw();
extern int FUN_140db8920(Actor const *self) throw();
extern void FUN_140c6c7d0(MagicTarget *self, float afSecondsElapsed) throw();
extern void FUN_140df6270(Actor *self, float afSecondsElapsed) throw();
extern void FUN_140df6450(Actor *self, float afSecondsElapsed) throw();
extern void FUN_140df6370(Actor *self, float afSecondsElapsed) throw();
extern void FUN_140df65a0(Actor *self, float afSecondsElapsed) throw();
extern bool FUN_140e13870(Actor *self) throw();
extern void FUN_140df6500(Actor *self, float afSecondsElapsed) throw();
extern void FUN_140e15ad0(Actor *self, float afElapsedTime) throw();
extern float FUN_140e47ba0(AIProcess const *self) throw();
extern void FUN_140e47bc0(AIProcess *self, float afValue) throw();

class Actor {
public:
    virtual void RefMethod0();
    virtual void RefMethod1();
    virtual void RefMethod2();
    virtual void RefMethod3();
    virtual void RefMethod4();
    virtual void RefMethod5();
    virtual void RefMethod6();
    virtual void RefMethod7();
    virtual void RefMethod8();
    virtual void RefMethod9();
    virtual void RefMethod10();
    virtual void RefMethod11();
    virtual void RefMethod12();
    virtual void RefMethod13();
    virtual void RefMethod14();
    virtual void RefMethod15();
    virtual void RefMethod16();
    virtual void RefMethod17();
    virtual void RefMethod18();
    virtual void RefMethod19();
    virtual void RefMethod20();
    virtual void RefMethod21();
    virtual void RefMethod22();
    virtual void RefMethod23();
    virtual void RefMethod24();
    virtual void RefMethod25();
    virtual void RefMethod26();
    virtual void RefMethod27();
    virtual void RefMethod28();
    virtual void RefMethod29();
    virtual void RefMethod30();
    virtual void RefMethod31();
    virtual void RefMethod32();
    virtual void RefMethod33();
    virtual void RefMethod34();
    virtual void RefMethod35();
    virtual void RefMethod36();
    virtual void RefMethod37();
    virtual void RefMethod38();
    virtual void RefMethod39();
    virtual void RefMethod40();
    virtual void RefMethod41();
    virtual void RefMethod42();
    virtual void RefMethod43();
    virtual void RefMethod44();
    virtual void RefMethod45();
    virtual void RefMethod46();
    virtual void RefMethod47();
    virtual void RefMethod48();
    virtual void RefMethod49();
    virtual void RefMethod50();
    virtual void RefMethod51();
    virtual void RefMethod52();
    virtual void RefMethod53();
    virtual void RefMethod54();
    virtual void RefMethod55();
    virtual void RefMethod56();
    virtual void RefMethod57();
    virtual void RefMethod58();
    virtual void RefMethod59();
    virtual void RefMethod60();
    virtual void RefMethod61();
    virtual void RefMethod62();
    virtual void RefMethod63();
    virtual void RefMethod64();
    virtual void RefMethod65();
    virtual void RefMethod66();
    virtual void RefMethod67();
    virtual void RefMethod68();
    virtual void RefMethod69();
    virtual void RefMethod70();
    virtual void RefMethod71();
    virtual void RefMethod72();
    virtual void RefMethod73();
    virtual void RefMethod74();
    virtual void RefMethod75();
    virtual void RefMethod76();
    virtual void RefMethod77();
    virtual void RefMethod78();
    virtual void RefMethod79();
    virtual void RefMethod80();
    virtual void RefMethod81();
    virtual void RefMethod82();
    virtual void RefMethod83();
    virtual void RefMethod84();
    virtual void RefMethod85();
    virtual void RefMethod86();
    virtual void RefMethod87();
    virtual void RefMethod88();
    virtual void RefMethod89();
    virtual void RefMethod90();
    virtual void RefMethod91();
    virtual void RefMethod92();
    virtual void RefMethod93();
    virtual void RefMethod94();
    virtual void RefMethod95();
    virtual void RefMethod96();
    virtual void RefMethod97();
    virtual void RefMethod98();
    virtual void RefMethod99();
    virtual void RefMethod100();
    virtual void RefMethod101();
    virtual void RefMethod102();
    virtual void RefMethod103();
    virtual void RefMethod104();
    virtual void RefMethod105();
    virtual void RefMethod106();
    virtual void RefMethod107();
    virtual void RefMethod108();
    virtual void RefMethod109();
    virtual void RefMethod110();
    virtual void RefMethod111();
    virtual void RefMethod112();
    virtual void RefMethod113();
    virtual void RefMethod114();
    virtual void RefMethod115();
    virtual void RefMethod116();
    virtual void RefMethod117();
    virtual void RefMethod118();
    virtual void RefMethod119();
    virtual void RefMethod120();
    virtual void RefMethod121();
    virtual void RefMethod122();
    virtual void RefMethod123();
    virtual void RefMethod124();
    virtual void RefMethod125();
    virtual void RefMethod126();
    virtual void RefMethod127();
    virtual void RefMethod128();
    virtual void RefMethod129();
    virtual void RefMethod130();
    virtual void RefMethod131();
    virtual void RefMethod132();
    virtual void RefMethod133();
    virtual void RefMethod134();
    virtual void RefMethod135();
    virtual void RefMethod136();
    virtual void RefMethod137();
    virtual void RefMethod138();
    virtual void RefMethod139();
    virtual void RefMethod140();
    virtual void RefMethod141();
    virtual void RefMethod142();
    virtual void RefMethod143();
    virtual void RefMethod144();
    virtual void RefMethod145();
    virtual void RefMethod146();
    virtual void RefMethod147();
    virtual void RefMethod148();
    virtual void RefMethod149();
    virtual void RefMethod150();
    virtual void RefMethod151();
    virtual void RefMethod152();
    virtual void RefMethod153();
    virtual void RefMethod154();
    virtual void RefMethod155();
    virtual void RefMethod156();
    virtual void RefMethod157();
    virtual void RefMethod158();
    virtual void RefMethod159();
    virtual void RefMethod160();
    virtual void RefMethod161();
    virtual void RefMethod162();
    virtual void RefMethod163();
    virtual void RefMethod164();
    virtual void RefMethod165();
    virtual void RefMethod166();
    virtual void RefMethod167();
    virtual void RefMethod168();
    virtual void RefMethod169();
    virtual void RefMethod170();
    virtual void RefMethod171();
    virtual void RefMethod172();
    virtual void RefMethod173();
    virtual void RefMethod174();
    virtual void RefMethod175();
    virtual void RefMethod176();
    virtual void RefMethod177();
    virtual void RefMethod178();
    virtual void RefMethod179();
    virtual void RefMethod180();
    virtual void RefMethod181();
    virtual void RefMethod182();
    virtual void RefMethod183();
    virtual void RefMethod184();
    virtual void RefMethod185();
    virtual void RefMethod186();
    virtual void RefMethod187();
    virtual void RefMethod188();
    virtual void RefMethod189();
    virtual void RefMethod190();
    virtual void RefMethod191();
    virtual bool IsDead(bool abNotEssential) const;
    char pad08[0x10 - 0x08];
    unsigned int formFlags;
    char pad14[0x110 - 0x14];
    MagicTarget magicTarget;
    char pad118[0x300 - 0x118];
    AIProcess *pCurrentProcess;
    char pad308[0x3c8 - 0x308];
    ActorMagicCaster *pMagicCastersA[4];
    char pad3e8[0x474 - 0x3e8];
    float fLastUpdate;

    bool IsDisabled() const { return ((formFlags >> 21) & 1) != 0; }
    bool CallIsDead(bool abNotEssential) const throw() {
        bool bDead = IsDead(abNotEssential);
        return bDead;
    }
    void UpdateMagic(float afDelta);
};

// src: PC_PDB_2019 0x140e147e0
void Actor::UpdateMagic(float afDelta) {
    if (IsDisabled())
        return;
    MemoryContextScope context(0x5c);
    float fCurrentTime = FUN_140f093c0(DAT_1458cee98);
    if (afDelta == 0.0f) {
        afDelta = fCurrentTime - fLastUpdate;
        if (fLastUpdate > fCurrentTime || fLastUpdate < 0.0f) {
            fLastUpdate = fCurrentTime;
            afDelta = 0.0f;
            if (fCurrentTime > 0.0f && fCurrentTime < DAT_142c56178) {
                fLastUpdate = 0.0f;
                afDelta = fCurrentTime;
            }
        }
    }
    FUN_140e07830(this, afDelta);
    if (FUN_140db8920(this) == 0 || FUN_140db8920(this) == 1) {
        for (int i = 0; i < 4; ++i) {
            if (pMagicCastersA[i])
                pMagicCastersA[i]->DoUpdate(afDelta);
        }
    }
    FUN_140c6c7d0(&magicTarget, afDelta);
    if (!CallIsDead(true) && pCurrentProcess) {
        FUN_140df6270(this, afDelta);
        FUN_140df6450(this, afDelta);
        FUN_140df6370(this, afDelta);
        FUN_140df65a0(this, afDelta);
        if (FUN_140e13870(this))
            FUN_140df6500(this, afDelta);
    }
    FUN_140e15ad0(this, afDelta);
    fLastUpdate = fCurrentTime;
    if (pCurrentProcess) {
        float fAbsorbTimer = FUN_140e47ba0(pCurrentProcess);
        if (fAbsorbTimer > 0.0f)
            FUN_140e47bc0(pCurrentProcess, fAbsorbTimer - afDelta);
    }
}
}   // namespace f4m_140e147e0
