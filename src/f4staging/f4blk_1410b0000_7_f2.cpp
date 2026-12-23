// src/f4staging/f4blk_1410b0000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cfloat>
#include <math.h>
#include <intrin.h>

// @f4 0x1410b7600
namespace f4m_1410b7600 {
class NiPoint3 {
public:
    float x, y, z;
    float GetUnclampedZAngleFromVector() const;
};

float GetAngleDelta(float a, float b);

class TESObjectREFR {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot40();
    virtual void slot41();
    virtual void slot42();
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual void slot47();
    virtual void slot48();
    virtual void slot49();
    virtual void slot50();
    virtual void slot51();
    virtual void slot52();
    virtual void slot53();
    virtual void slot54();
    virtual void slot55();
    virtual void slot56();
    virtual void slot57();
    virtual void slot58();
    virtual void slot59();
    virtual void slot60();
    virtual void slot61();
    virtual void slot62();
    virtual void slot63();
    virtual void slot64();
    virtual void slot65();
    virtual void slot66();
    virtual void slot67();
    virtual void slot68();
    virtual void slot69();
    virtual void slot70();
    virtual void slot71();
    virtual void slot72();
    virtual void slot73();
    virtual void slot74();
    virtual void slot75();
    virtual void slot76();
    virtual void slot77();
    virtual void slot78();
    virtual void slot79();
    virtual void slot80();
    virtual void slot81();
    virtual void slot82();
    virtual void slot83();
    virtual void slot84();
    virtual void slot85();
    virtual void slot86();
    virtual void slot87();
    virtual void slot88();
    virtual void slot89();
    virtual void slot90();
    virtual void slot91();
    virtual void slot92();
    virtual void slot93();
    virtual void slot94();
    virtual void slot95();
    virtual void slot96();
    virtual void slot97();
    virtual void slot98();
    virtual void slot99();
    virtual void slot100();
    virtual void slot101();
    virtual void slot102();
    virtual void slot103();
    virtual void slot104();
    virtual void slot105();
    virtual void slot106();
    virtual void slot107();
    virtual void slot108();
    virtual void slot109();
    virtual void slot110();
    virtual void slot111();
    virtual void slot112();
    virtual void slot113();
    virtual void slot114();
    virtual void slot115();
    virtual void slot116();
    virtual void slot117();
    virtual void slot118();
    virtual void slot119();
    virtual void slot120();
    virtual void slot121();
    virtual void slot122();
    virtual void slot123();
    virtual void slot124();
    virtual void slot125();
    virtual void slot126();
    virtual void slot127();
    virtual void slot128();
    virtual void slot129();
    virtual void slot130();
    virtual void slot131();
    virtual void slot132();
    virtual void slot133();
    virtual void slot134();
    virtual void slot135();
    virtual void slot136();
    virtual void slot137();
    virtual void slot138();
    virtual void slot139();
    virtual void slot140();
    virtual void slot141();
    virtual void slot142();
    virtual void slot143();
    virtual void slot144();
    virtual void slot145();
    virtual void slot146();
    virtual void slot147();
    virtual void slot148();
    virtual void slot149();
    virtual void slot150();
    virtual void slot151();
    virtual void slot152();
    virtual void slot153();
    virtual void slot154();
    virtual void slot155();
    virtual void slot156();
    virtual void slot157();
    virtual void slot158();
    virtual void slot159();
    virtual void slot160();
    virtual void slot161();
    virtual void slot162();
    virtual void slot163();
    virtual void slot164();
    virtual void slot165();
    virtual void slot166();
    virtual void slot167();
    virtual void slot168();
    virtual void slot169();
    virtual void slot170();
    virtual void slot171();
    virtual void GetVelocity(NiPoint3& arVelocity);  // vtable +0x560
    char pad[0xc8];
    NiPoint3 position;  // 0xd0
};

class CombatUtilities {
public:
    static float CalculateVelocityAngle(TESObjectREFR* apRef, NiPoint3 const& arLocation);
};

// src: PC_PDB_2019 0x1410b7600
float CombatUtilities::CalculateVelocityAngle(TESObjectREFR* apRef, NiPoint3 const& arLocation)
{
    float angle = -FLT_MAX;
    if (apRef != 0) {
        NiPoint3 velocity;
        NiPoint3 locationVec;
        apRef->GetVelocity(velocity);
        if (velocity.y * velocity.y + velocity.x * velocity.x > 9.99999905104687e-9f) {
            locationVec.x = arLocation.x - apRef->position.x;
            locationVec.y = arLocation.y - apRef->position.y;
            locationVec.z = arLocation.z - apRef->position.z;
            float velocityAngle = velocity.GetUnclampedZAngleFromVector();
            float locationAngle = (locationVec.x == 0.0f && locationVec.y == 0.0f)
                ? velocityAngle : locationVec.GetUnclampedZAngleFromVector();
            float delta = GetAngleDelta(locationAngle, velocityAngle);
            angle = delta < 0.0f ? -delta : delta;
        }
    }
    return angle;
}
}   // namespace f4m_1410b7600

// @f4 0x1410b7a30
namespace f4m_1410b7a30 {
class Actor;
enum FormType {
  kENCH = 24,
  kSPEL = 25,
  kSCRL = 26,
  kARMO = 29,
  kLIGH = 34,
  kWEAP = 43,
  kAMMO = 44,
  kSHOU = 123
};
class TESForm {
public:
  char formState[0x1a];
  unsigned char cFormType;
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData() throw();
  long refCount;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *) throw();
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *old = spInstanceData;
    if (old && !_InterlockedDecrement(&old->refCount))
      delete old;
  }
};
class TESAmmo;
class TESObjectWEAP {
public:
  struct InstanceData : TBO_InstanceData {
    char settings[0x68 - 16];
    TESForm *pAmmo;
    char projectileSettings[0xc8 - 0x70];
    float fSpeed;
    char ranges[8];
    float fMaxRange;
    char falloff[8];
    float fOutOfRangeDamageMult;
    char tuning[0x137 - 0xe4];
    signed char eType;
  };
  char objectData[0xd0];
  TESForm *enchantment;
  char formFields[0x198 - 0xd8];
  InstanceData WeaponData;
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  BGSObjectInstanceT(TESForm *p, TBO_InstanceData *d)
      : BGSObjectInstance(p, d) {}
  T *object() const { return reinterpret_cast<T *>(pObject); }
  typename T::InstanceData *data() const {
    return static_cast<typename T::InstanceData *>(spInstanceData);
  }
};
typedef BGSObjectInstanceT<TESObjectWEAP> BGSObjectInstanceWeapon;
class BGSExplosion {
public:
  char data[0x128];
  float radius;
};
class BGSProjectile {
public:
  char formData[0xc0];
  unsigned flags;
  float gravity, speed;
  char collision[0xe8 - 0xcc];
  BGSExplosion *explosion;
};
class CombatRange {
public:
  float fMinRange, fMaxRange;
};
class MagicItem {
public:
  typedef TBO_InstanceData InstanceData;
  struct Methods {
    void *forms[0x358 / 8];
    int (*GetDelivery)(MagicItem *);
  } *methods;
};
class EffectSetting {
public:
  char formData[0xe0];
  BGSProjectile *projectile;
};
class SpellItem : public TESForm {};
class TESShout {
public:
  enum VariationID { First, Second, Third };
  VariationID GetHighestVariation() const;
  SpellItem *GetHighestVariationSpell() const {
    VariationID index = GetHighestVariation();
    const Variation &variation = pVariationsA[index];
    return variation.spell;
  }
  char formData[0x68];
  struct Variation {
    void *word;
    SpellItem *spell;
    float recovery;
  } pVariationsA[3];
};
extern float FUN_1410aeac0(Actor *, const BGSObjectInstanceWeapon &) throw();
extern BGSProjectile *
FUN_14034c870(const TESObjectWEAP *, const TESAmmo *,
              const TESObjectWEAP::InstanceData *) throw();
extern float FUN_1406607d0(float) throw();
extern float FUN_1403f8540(const Actor *) throw();
extern float FUN_14065fff0(float) throw();
extern EffectSetting *FUN_140078040(MagicItem *) throw();
extern float FUN_1410afde0(BGSProjectile *, float) throw();

extern const CombatRange DAT_145a5cd90;
extern float DAT_14371cc40, DAT_14371cda8, DAT_14371cd90, DAT_14371cc28,
    DAT_14371ea70, DAT_14371ea88, DAT_14371cd78;
class CombatUtilities {
public:
  static void CalculateItemRanges(Actor *, const BGSObjectInstance &,
                                  CombatRange &, TESForm *) throw();
};
// src: PC_PDB_2019 0x1410b7a30
void CombatUtilities::CalculateItemRanges(Actor *apAttacker,
                                          const BGSObjectInstance &arItem,
                                          CombatRange &arRange,
                                          TESForm *apSecondaryItem) throw() {
  arRange = DAT_145a5cd90;
  BGSProjectile *projectile = 0;
  float speed = 0.f;
  TESForm *item = arItem.pObject;
  if (!item)
    arRange.fMaxRange =
        FUN_1410aeac0(apAttacker, BGSObjectInstanceWeapon(0, 0));
  else
    switch (static_cast<int>(item->cFormType)) {
    case kWEAP: {
      BGSObjectInstanceWeapon weapon(item, arItem.spInstanceData);
      signed char type = weapon.object()->WeaponData.eType;
      if (static_cast<unsigned>(type + 1) <= 7)
        arRange.fMaxRange = FUN_1410aeac0(apAttacker, weapon);
      else if ((type == 7 || type == 9) ||
               static_cast<unsigned char>(type - 10) <= 1) {
        if (!apSecondaryItem)
          apSecondaryItem = weapon.data() ? weapon.data()->pAmmo
                                          : weapon.object()->WeaponData.pAmmo;
        TESAmmo *ammo = apSecondaryItem && apSecondaryItem->cFormType == kAMMO
                            ? reinterpret_cast<TESAmmo *>(apSecondaryItem)
                            : 0;
        projectile = FUN_14034c870(weapon.object(), ammo, weapon.data());
        float mult =
            weapon.object()->WeaponData.eType == 7
                ? (weapon.data()
                       ? FUN_1406607d0(weapon.data()->fSpeed)
                       : FUN_1406607d0(weapon.object()->WeaponData.fSpeed))
                : 1.f;
        speed = projectile ? mult * projectile->speed : 0.f;
        if ((weapon.data()
                 ? weapon.data()->fOutOfRangeDamageMult
                 : weapon.object()->WeaponData.fOutOfRangeDamageMult) <= 0.f)
          arRange.fMaxRange = weapon.data()
                                  ? weapon.data()->fMaxRange
                                  : weapon.object()->WeaponData.fMaxRange;
      } else if (type == 8 && weapon.object()->enchantment)
        CalculateItemRanges(
            apAttacker,
            BGSObjectInstanceT<MagicItem>(weapon.object()->enchantment, 0),
            arRange, 0);
      break;
    }
    case kARMO:
    case kLIGH:
      arRange.fMaxRange = FUN_1403f8540(apAttacker) * FUN_14065fff0(1.f);
      break;
    case kENCH:
    case kSPEL:
    case kSCRL: {
      MagicItem *magic = reinterpret_cast<MagicItem *>(item);
      switch (magic->methods->GetDelivery(magic)) {
      case 2:
        projectile = FUN_140078040(magic)->projectile;
        break;
      case 3:
      case 4:
        arRange.fMaxRange = DAT_14371cc40;
        break;
      }
      break;
    }
    case kSHOU: {
      TESShout *shout = reinterpret_cast<TESShout *>(item);
      CalculateItemRanges(
          apAttacker,
          BGSObjectInstanceT<MagicItem>(shout->GetHighestVariationSpell(), 0),
          arRange, 0);
      break;
    }
    }
  if (projectile) {
    float range = FUN_1410afde0(projectile, speed);
    arRange.fMaxRange = arRange.fMaxRange > 0 && arRange.fMaxRange < range
                            ? arRange.fMaxRange
                            : range;
    float adjusted =
        ((projectile->flags & 0x7f0000) == 0x20000 ? DAT_14371cda8
                                                   : DAT_14371cd90) *
        arRange.fMaxRange;
    arRange.fMaxRange = adjusted < DAT_14371cc28 ? adjusted : DAT_14371cc28;
    float minRange = arRange.fMaxRange > DAT_14371ea70 ? DAT_14371ea88 : 0.f;
    arRange.fMinRange =
        arRange.fMinRange > minRange ? arRange.fMinRange : minRange;
    if (projectile->explosion) {
      float radius = projectile->explosion->radius;
      minRange = arRange.fMinRange > radius ? arRange.fMinRange : radius;
      arRange.fMinRange =
          minRange < arRange.fMaxRange ? minRange : arRange.fMaxRange;
    }
  }
  float limit = arRange.fMaxRange - DAT_14371cd78;
  limit = limit > 0.f ? limit : 0.f;
  arRange.fMinRange = arRange.fMinRange < limit ? arRange.fMinRange : limit;
}
}   // namespace f4m_1410b7a30

// @f4 0x1410b7ee0
namespace f4m_1410b7ee0 {
extern "C" void FUN_1410b7a30(void* self, void* a, void* out);
extern "C" float FUN_1412403e0(void* self, void* a, void* b);
extern "C" float DAT_142c48d68;

struct Cls_1410b7ee0 {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
    uint8_t unk1b[0x2cf - 0x1b];
    uint8_t unk2cf;
};

extern "C" float FUN_1410b7ee0(Cls_1410b7ee0* self, void* a, void** b)
{
    void* local = nullptr;
    FUN_1410b7a30(self, b, &local);
    float result;
    void* rax = *b;
    if (rax != nullptr && *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(rax) + 0x1a) == 0x2b) {
        uint8_t v = *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(rax) + 0x2cf);
        uint8_t d = static_cast<uint8_t>(v - 7);
        if ((d & 0xfd) == 0) {
            result = FUN_1412403e0(self, a, b);
            goto done;
        }
    }
    result = DAT_142c48d68;
done:
    float xmm1 = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(&local) + 4);
    if (xmm1 < result) {
        result = xmm1;
    }
    return result;
}
}   // namespace f4m_1410b7ee0
