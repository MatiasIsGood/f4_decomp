// src/f4staging/f4blk_140c00000_a_f5_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include <stdint.h>
#include <math.h>
#include <new>

// @f4 0x140c0ac70
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140c0ac70 {
#define BSTARRAY_SPECIAL_MEMBERS

class TESForm;
class Actor;
class TESAmmo;
class EnchantmentItem;
class ActorValueInfo;
class ExtraDataList;
// src: PDB 1.10.155 (struct template with its two members)
template <class TupleKey, class TupleValue> struct BSTTuple {
  TupleKey First;
  TupleValue Second;
};
// src: PDB 1.10.155 (struct template over the heap allocator and base, its begin and end accessors)
template <class TElement> struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
  TElement *begin() const { return !size ? 0 : static_cast<TElement *>(data); }
  TElement *end() const { return !size ? 0 : static_cast<TElement *>(data) + size; }
};
extern bool FUN_141b10e10(BSTArrayBase *, void *, void *, unsigned, unsigned,
                          unsigned);
// src: PDB 1.10.155 (class template, the scrap allocator base at +0x0 and the element-count base at +0x18)
template <class TElement> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  void AddDamage(unsigned key, const float &damage) {
    unsigned index = ~0u;
    for (unsigned i = 0; i < size && index == ~0u; ++i)
      if (key == static_cast<TElement *>(data)[i].First)
        index = i;
    if (index != ~0u)
      static_cast<TElement *>(data)[index].Second += damage;
  }
};
typedef BSScrapArray<BSTTuple<unsigned, float>> DamageValues;
// src: PDB 1.10.155 (class, its destructor and the form-type byte at +0x1a)
class TESForm {
public:
  virtual ~TESForm();
  uint8_t unknown008[0x12];
  unsigned char cFormType;
};
// src: PDB 1.10.155 (class, base)
class BGSExplosion : public TESForm {};
// src: PDB 1.10.155 (struct, member pExplosionType at +0x28; the rest is one offset-named gap)
struct BGSProjectileData {
  uint8_t unknown000[0x28];
  BGSExplosion *pExplosionType;
};
// src: PDB 1.10.155 (class, member Data at +0xc0, GetExplosion)
class BGSProjectile {
public:
  uint8_t unknown000[0xc0];
  BGSProjectileData Data;
  BGSExplosion *GetExplosion() const { return Data.pExplosionType; }
};
// src: PDB 1.10.155 (class, its virtual functions in slot order, the reference count at +0x8)
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  virtual class BGSKeywordForm *GetKeywordData() const;
  virtual void DeleteKeywordData();
  virtual void CreateKeywordData();
  virtual class BGSBlockBashData *GetBlockBashData() const;
  virtual void DeleteBlockBashData();
  virtual void CreateBlockBashData();
  virtual ItemArray<EnchantmentItem *> *GetEnchantmentArray() const;
  unsigned int uiRefCount;
};
// src: PDB 1.10.155 (class, nested RangedData and InstanceData with their members at +0x68, +0x98 and +0xb0 in
// the instance data, nested Data, member WeaponData at +0x198, GetBaseInstanceData in slot 87 (offset +0x2b8,
// the eighty-six slots before it are the offset-named gaps) and GetOverrideProjectile with its parameter)
class TESObjectWEAP : public TESForm {
public:
  struct RangedData {
    BGSProjectile *pOverrideProjectile;
    uint8_t unknown008[0x28];
  };
  struct InstanceData : public TBO_InstanceData {
    uint8_t unknown010[0x58];
    TESAmmo *pAmmo;
    uint8_t unknown070[0x28];
    RangedData *pRangedData;
    uint8_t unknown0a0[0x10];
    ItemArray<BSTTuple<TESForm *, unsigned>> *pDamageTypesA;
  };
  struct Data : public InstanceData {};
  virtual void gap008();
  virtual void gap010();
  virtual void gap018();
  virtual void gap020();
  virtual void gap028();
  virtual void gap030();
  virtual void gap038();
  virtual void gap040();
  virtual void gap048();
  virtual void gap050();
  virtual void gap058();
  virtual void gap060();
  virtual void gap068();
  virtual void gap070();
  virtual void gap078();
  virtual void gap080();
  virtual void gap088();
  virtual void gap090();
  virtual void gap098();
  virtual void gap0a0();
  virtual void gap0a8();
  virtual void gap0b0();
  virtual void gap0b8();
  virtual void gap0c0();
  virtual void gap0c8();
  virtual void gap0d0();
  virtual void gap0d8();
  virtual void gap0e0();
  virtual void gap0e8();
  virtual void gap0f0();
  virtual void gap0f8();
  virtual void gap100();
  virtual void gap108();
  virtual void gap110();
  virtual void gap118();
  virtual void gap120();
  virtual void gap128();
  virtual void gap130();
  virtual void gap138();
  virtual void gap140();
  virtual void gap148();
  virtual void gap150();
  virtual void gap158();
  virtual void gap160();
  virtual void gap168();
  virtual void gap170();
  virtual void gap178();
  virtual void gap180();
  virtual void gap188();
  virtual void gap190();
  virtual void gap198();
  virtual void gap1a0();
  virtual void gap1a8();
  virtual void gap1b0();
  virtual void gap1b8();
  virtual void gap1c0();
  virtual void gap1c8();
  virtual void gap1d0();
  virtual void gap1d8();
  virtual void gap1e0();
  virtual void gap1e8();
  virtual void gap1f0();
  virtual void gap1f8();
  virtual void gap200();
  virtual void gap208();
  virtual void gap210();
  virtual void gap218();
  virtual void gap220();
  virtual void gap228();
  virtual void gap230();
  virtual void gap238();
  virtual void gap240();
  virtual void gap248();
  virtual void gap250();
  virtual void gap258();
  virtual void gap260();
  virtual void gap268();
  virtual void gap270();
  virtual void gap278();
  virtual void gap280();
  virtual void gap288();
  virtual void gap290();
  virtual void gap298();
  virtual void gap2a0();
  virtual void gap2a8();
  virtual void gap2b0();
  virtual const InstanceData *GetBaseInstanceData() const;
  BGSProjectile *GetOverrideProjectile(const InstanceData *apData) const {
    if (apData && apData->pRangedData)
      return apData->pRangedData->pOverrideProjectile;
    if (WeaponData.pRangedData)
      return WeaponData.pRangedData->pOverrideProjectile;
    return 0;
  }
  uint8_t unknown020[0x178];
  Data WeaponData;
};
// src: PDB 1.10.155 (class, its virtual destructor and the enchantment member at +0x8)
class TESEnchantableForm {
public:
  virtual ~TESEnchantableForm();
  EnchantmentItem *pFormEnchanting;
};
// src: PDB 1.10.155 (class, the nested Stack class with the extra-data member at +0x18, and the object member at +0x0)
class BGSInventoryItem {
public:
  class Stack {
  public:
    uint8_t unknown000[0x18];
    ExtraDataList *spExtra;
  };
  TESForm *pObject;
};
// src: PDB 1.10.155 (class, its object and instance-data members, its constructor and its destructor)
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
  ~BGSObjectInstance() {
    TBO_InstanceData *previous = spInstanceData;
    if (previous && !_InterlockedDecrement(reinterpret_cast<long *>(&previous->uiRefCount)))
      delete previous;
  }
};
// src: PDB 1.10.155 (class, base)
class Actor : public TESForm {};
// src: PDB 1.10.155 (class, the damage-resistance member at +0xa8; the rest is one offset-named gap)
class ActorValue {
public:
  uint8_t unknown000[0xa8];
  ActorValueInfo *pDAMAGE_RESISTANCE;
};
// src: PDB 1.10.155 (member, the constructors, the destructor, the conversion and the dereference)
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  NiPointer(T *apObject) : m_pObject(apObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};
// src: PDB 1.10.155 (class, base)
class PlayerCharacter : public Actor {};
extern NiPointer<PlayerCharacter> pPlayer; // the player
extern ActorValue &FUN_14006b1f0(); // BSTSingletonImplicit<ActorValue>::QInstance
extern TESObjectWEAP::InstanceData *FUN_14008a430(const ExtraDataList *); // ExtraDataList::GetInstanceData
extern float FUN_14008b320(const ExtraDataList *); // ExtraDataList::GetHealthPerc
extern float FUN_140661c40(const BGSObjectInstance &, const TESAmmo *, // CombatFormulas::GetWeaponDisplayDamage
                           float);
extern unsigned FUN_140af1660(); // InventoryUserUIUtils::GetNumDamagePositions
extern unsigned FUN_140af15e0(const ActorValueInfo &); // InventoryUserUIUtils::GetDamageTypePosition
extern bool FUN_140560d00(int, Actor *, ...); // BGSEntryPoint::HandleEntryPoint
extern EnchantmentItem *FUN_140098fd0(const ExtraDataList *); // ExtraDataList::GetEnchantment
// src: PDB 1.10.155 (the damage-type lambda's captures in their order: the weapon instance, the multiplier, the damage and the damage values)
struct VisitDamage {
  BGSObjectInstance &weapon;
  float &multiplier;
  float &damage;
  DamageValues &values;
};
// src: PDB 1.10.155 (the enchantment lambda's single capture)
struct VisitEnchantment {
  DamageValues &values;
};
extern int FUN_140c11fb0(const VisitDamage &, TESForm *, unsigned); // the damage-type lambda call operator
extern int FUN_140c120f0(const VisitEnchantment &, EnchantmentItem *); // EnchantmentVisitor::operator()

namespace PipboyInventoryUtils {
// src: PC_PDB_2019 0x140c0ac70
void FillDamageTypeInfo(const BGSInventoryItem &arItem,
                        const BGSInventoryItem::Stack *apStack,
                        DamageValues &aDamageValuesPerType) {
  TESObjectWEAP *weapon = static_cast<TESObjectWEAP *>(arItem.pObject); // the item's weapon form
  if (!weapon || weapon->cFormType != 0x2b)
    return;
  TESObjectWEAP::InstanceData *data = apStack ? FUN_14008a430(apStack->spExtra) : 0; // the stack instance data
  if (!data)
    data = const_cast<TESObjectWEAP::InstanceData *>(weapon->GetBaseInstanceData());
  BGSObjectInstance weapInstance(weapon, data);
  TESAmmo *ammo = // Q14: the ammo to display damage for, kept for the bytes (the PDB lists no such local); 1113 B with it (exact), 1113 B without it with 533 bytes differing
      weapInstance.spInstanceData
          ? static_cast<TESObjectWEAP::InstanceData *>(weapInstance.spInstanceData)->pAmmo
          : static_cast<TESObjectWEAP *>(weapInstance.pObject)->WeaponData.pAmmo;
  float fDamage = FUN_140661c40(
      weapInstance, ammo,
      apStack ? FUN_14008b320(apStack->spExtra) : 1.0f);
  if (FUN_140af1660()) {
    unsigned key = 1;
    do {
      unsigned index = ~0u;
      if (!aDamageValuesPerType.size)
        index = 0;
      else {
        int low = 0, high = aDamageValuesPerType.size - 1;
        while (low <= high && index == ~0u) {
          unsigned mid = low + ((high - low) >> 1);
          if (key <= static_cast<BSTTuple<unsigned, float> *>(aDamageValuesPerType.data)[mid].First) {
            if (static_cast<BSTTuple<unsigned, float> *>(aDamageValuesPerType.data)[mid].First > key)
              high = mid - 1;
            else
              index = mid;
          } else
            low = mid + 1;
        }
        if (index == ~0u)
          index = low;
      }
      if (index != ~0u) {
        bool added;
        {
          BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&aDamageValuesPerType);
          added = FUN_141b10e10(&aDamageValuesPerType, &functor,
                                aDamageValuesPerType.data,
                                aDamageValuesPerType.capacity, index,
                                sizeof(BSTTuple<unsigned, float>));
        }
        if (added) {
          BSTTuple<unsigned, float> *dest = static_cast<BSTTuple<unsigned, float> *>(aDamageValuesPerType.data) + index;
          if (dest) {
            dest->First = key;
            dest->Second = 0.0f;
          }
        }
      }
    } while (++key - 1 < FUN_140af1660());
  }
  if (fabsf(fDamage) > 0.0001f)
    aDamageValuesPerType.AddDamage(
        FUN_140af15e0(*FUN_14006b1f0().pDAMAGE_RESISTANCE), fDamage);
  if (data) {
    float generalDamageMult = 1.0f;
    BGSObjectInstance playerInstance(pPlayer, 0);
    FUN_140560d00(0x23, pPlayer, &weapInstance, 0, &generalDamageMult);
    VisitDamage visit = {weapInstance, generalDamageMult, fDamage, // Q14: the damage-type visit captures, kept for the bytes (the PDB lists no such local); 1113 B with it (exact), 1112 B without it with 537 bytes differing
                         aDamageValuesPerType};
    auto types = data->pDamageTypesA; // the damage-type array
    if (types) {
      for (auto it = types->begin(), end = types->end(); it != end; ++it)
        if (!FUN_140c11fb0(visit, it->First, it->Second))
          break;
    }
  }
  VisitEnchantment forEachEnchantment = {aDamageValuesPerType};
  const ExtraDataList *extra = apStack ? apStack->spExtra : 0; // the stack extra data
  TESObjectWEAP::InstanceData *enchantData = data; // the instance data for the enchantments
  TESEnchantableForm *form = dynamic_cast<TESEnchantableForm *>(weapInstance.pObject); // the weapon as an enchantable form
  if (form) {
    if (!enchantData && extra)
      enchantData = FUN_14008a430(extra);
    if (enchantData) {
      auto enchants = enchantData->GetEnchantmentArray();
      if (enchants)
        for (auto it = enchants->begin(), end = enchants->end(); it != end;
             ++it)
          if (FUN_140c120f0(forEachEnchantment, *it) != 1)
            break;
    }
    EnchantmentItem *enchantment = form->pFormEnchanting; // the weapon enchantment
    if (!enchantment && extra)
      enchantment = FUN_140098fd0(extra);
    FUN_140c120f0(forEachEnchantment, enchantment);
  }
  const BGSProjectile *projectile = weapon->GetOverrideProjectile(data); // the override projectile
  TESForm *explosion = projectile ? static_cast<TESForm *>(projectile->GetExplosion()) : 0; // the projectile explosion type
  if (explosion) {
    form = dynamic_cast<TESEnchantableForm *>(explosion);
    if (form)
      FUN_140c120f0(forEachEnchantment, form->pFormEnchanting);
  }
}
} // namespace PipboyInventoryUtils
}   // namespace f4m_140c0ac70
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
