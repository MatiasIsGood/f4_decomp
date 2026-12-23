// src/f4staging/f4blk_140e30000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <limits.h>
#include <stddef.h>

// @f4 0x140e33a70
namespace f4m_140e33a70 {
struct Heap;
extern Heap DAT_1438cc980;
extern unsigned DAT_1438cce00;
void FUN_141b0f450(Heap *, unsigned *);
void *FUN_141b0efd0(Heap *, size_t, unsigned, bool);

static inline void *allocate(size_t size) {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
  return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

struct TESForm {
  void **methods;
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  unsigned short gameFlags;
  enum FormKind { ArmorForm = 29, WeaponForm = 43, AmmoForm = 44 };
  unsigned char formType;
  int type() const { return formType; }
};
struct TESObjectARMO : TESForm {
  char armorData[0x2a4 - sizeof(TESForm)];
  unsigned short rating;
};
struct TESObjectWEAP : TESForm {
  char weaponData[0x2cf - sizeof(TESForm)];
  enum Kind : signed char {
    None = -1,
    HandToHand,
    OneHandSword,
    OneHandDagger,
    OneHandAxe,
    OneHandMace,
    TwoHandSword,
    TwoHandAxe,
    Bow,
    Staff,
    Gun
  };
  Kind weaponType;
};

struct TESAmmo : TESForm {};
struct BGSInventoryItem {
  TESForm *object;
  void *stacks;
  unsigned FUN_1401a61d0();
};
enum PackageObjectType {
  Armor = 2,
  AnyWeapon = 11,
  Clothing = 16,
  Wearable = 17,
  MeleeWeapons = 19,
  RangedWeapons = 20
};
struct ObjectHandle {
  unsigned value;
  ObjectHandle &operator=(const ObjectHandle &other) {
    value = other.value;
    return *this;
  }
};
struct FoundItem {
  ObjectHandle owner;
  TESForm *object;
  unsigned count, limit;
  void *extra;
  int type;
  unsigned short flags;
  FoundItem() {
    extra = 0;
    owner.value = 0;
    object = 0;
    flags = 0;
    type = -1;
    count = 0;
    limit = INT_MAX;
  }
  static void *operator new(size_t n) { return allocate(n); }
};
struct FoundItemList {
  FoundItem *item;
  FoundItemList *next;
  FoundItemList(FoundItem *value) : item(value), next(0) {}
  static void *operator new(size_t n) { return allocate(n); }
};
struct InventoryQuery {
  FoundItemList *results;
  PackageObjectType category;
  ObjectHandle owner;
};
unsigned FUN_140e33a70(InventoryQuery &query, BGSInventoryItem &entry) {
  TESForm *object = entry.object;
  if (object) {
    int kind = entry.object->type();
    TESObjectARMO *armor =
        kind == TESForm::ArmorForm ? static_cast<TESObjectARMO *>(object) : 0;
    TESObjectWEAP *weapon =
        kind == TESForm::WeaponForm ? static_cast<TESObjectWEAP *>(object) : 0;
    TESAmmo *ammo =
        kind == TESForm::AmmoForm ? static_cast<TESAmmo *>(object) : 0;
    bool matches = false;
    switch (query.category) {
    case AnyWeapon:
      matches = weapon != 0;
      break;
    case RangedWeapons:
      if (weapon) {
        switch (weapon->weaponType) {
        case TESObjectWEAP::Bow:
        case TESObjectWEAP::Staff:
        case TESObjectWEAP::Gun:
          matches = true;
          break;
        }
      }
      break;
    case MeleeWeapons:
      if (weapon && static_cast<unsigned>(weapon->weaponType + 1) <= 7u)
        matches = true;
      break;
    case Wearable:
      matches = ammo || armor || weapon;
      break;
    case Armor:
      matches = armor && static_cast<float>(armor->rating) > 0.f;
      break;
    case Clothing:
      matches = armor && static_cast<float>(armor->rating) == 0.f;
      break;
    }
    if (matches) {
      FoundItem *result = new FoundItem();
      result->object = entry.object;
      result->count = entry.FUN_1401a61d0();
      result->owner = query.owner;
      result->type = 2;
      FoundItemList &head = *query.results;
      if (head.item) {
        FoundItemList *node = new FoundItemList(head.item);
        node->next = head.next;
        head.next = node;
      }
      head.item = result;
    }
  }
  return 1;
}
}   // namespace f4m_140e33a70
