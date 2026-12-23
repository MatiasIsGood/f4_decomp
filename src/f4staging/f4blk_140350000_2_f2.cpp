// src/f4staging/f4blk_140350000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140352b60
namespace f4m_140352b60 {
enum WeaponFlagBit {
  unusedInCombat = 6,
  chargingAttack = 9,
  automatic = 15,
  notPlayable = 20,
  boltAction = 22
};
struct WeaponInstance {
  template <unsigned Bit> unsigned char bit() const {
    return static_cast<unsigned char>(flags >> Bit) & 1;
  }
  virtual void destroy();
  virtual void *animationData();
  char data[0x108];
  unsigned flags;
  char ammo[0x1c];
  unsigned short capacity;
};
struct Weapon {
  char form[0x2a8];
  unsigned flags;
  char ammunition[0x1c];
  unsigned short capacity;
  char timing[5];
  signed char kind;
  template <unsigned Bit> unsigned char bit() const {
    return static_cast<unsigned char>(flags >> Bit) & 1;
  }
  template <unsigned Bit>
  unsigned char test(const WeaponInstance *instance) const {
    return instance ? instance->bit<Bit>() : bit<Bit>();
  }
};
struct ActorBase;
struct Actor;
struct ActorMethods {
  void (*methods[170])();
  void (*setBase)(Actor *, ActorBase *);
};
struct Actor {
  ActorMethods *methods;
};
struct DataHandler;
struct FindWeaponActor {
  ActorBase **result;
  Weapon *weapon;
};
extern DataHandler *DAT_1458cf080;
extern ActorBase *FUN_140152c90(unsigned);
extern void FUN_140355a60(DataHandler *, unsigned, FindWeaponActor &);
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *, int *);
extern void *FUN_141b0efd0(MemoryManager *, size_t, size_t, bool);
extern Actor *FUN_140d6e9a0(void *, unsigned);
extern void FUN_140153f00(Actor *);
struct AnimationTag {
  const char *name;
};
extern const AnimationTag *FUN_140158810();
extern AnimationTag DAT_1458d53b0, DAT_1458d53c8;
extern float FUN_140352780(ActorBase *, Actor *, Weapon *, void *, unsigned,
                           const char *, const AnimationTag *);
extern unsigned *FUN_140411410(Actor *, unsigned *);
extern void FUN_140127fd0(unsigned *);
bool FUN_140352b60(Weapon *weapon, WeaponInstance *instance, float &attack,
                   float &fire, float &reload, float &bolt) {
  attack = fire = reload = bolt = -1.0f;
  if (!(weapon->test<unusedInCombat>(0))) {
    ActorBase *base = 0;
    if (!(weapon->test<notPlayable>(instance)))
      base = FUN_140152c90(7);
    else {
      FindWeaponActor search = {&base, weapon};
      FUN_140355a60(DAT_1458cf080, 45, search);
    }
    if (base) {
      if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
      void *memory = FUN_141b0efd0(&DAT_1438cc980, 0x490, 16, true);
      Actor *actor = memory ? FUN_140d6e9a0(memory, 0) : 0;
      FUN_140153f00(actor);
      actor->methods->setBase(actor, base);
      void *data = instance ? instance->animationData() : 0;
      unsigned action;
      if (unsigned(int(weapon->kind) + 1) <= 7)
        action = 37;
      else if (static_cast<unsigned char>(weapon->kind - 10) <= 1)
        action = 118;
      else
        action = weapon->test<automatic>(instance) ? 116 : 113;
      attack =
          FUN_140352780(base, actor, weapon, data, action,
                        "finding length of attack animation", FUN_140158810());
      if (weapon->test<chargingAttack>(instance))
        action = 114;
      fire =
          (weapon->kind == 7 || weapon->kind == 9) ||
                  (static_cast<unsigned char>(weapon->kind - 10) <= 1)
              ? FUN_140352780(base, actor, weapon, data, action,
                              "length of fire animation",
                              action == 114 ? FUN_140158810() : &DAT_1458d53b0)
              : -1.0f;
      reload = (weapon->kind == 7 || weapon->kind == 9) &&
                       (instance ? instance->capacity : weapon->capacity)
                   ? FUN_140352780(base, actor, weapon, data, 108,
                                   "length of reload animation", &DAT_1458d53c8)
                   : -1.0f;
      bolt = (weapon->kind == 7 || weapon->kind == 9) &&
                     (weapon->test<boltAction>(instance))
                 ? FUN_140352780(base, actor, weapon, data, 109,
                                 "length of bolt charge animation",
                                 FUN_140158810())
                 : -1.0f;
      unsigned handle;
      FUN_140127fd0(FUN_140411410(actor, &handle));
    }
  }
  return attack > 0 || fire >= 0 || reload > 0 || bolt > 0;
}
}   // namespace f4m_140352b60
