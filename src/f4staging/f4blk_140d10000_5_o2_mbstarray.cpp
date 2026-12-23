// src/f4staging/f4blk_140d10000_5_o2_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <new>
#include <string.h>

// @f4 0x140d150b0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140d150b0 {
#define BSTARRAY_SPECIAL_MEMBERS

class BGSLoadGameBuffer;
class BGSSaveLoadGame;
extern bool FUN_140d06bc0(BGSLoadGameBuffer *, unsigned &);
extern void FUN_140d06e20(BGSLoadGameBuffer *, void *, unsigned, unsigned);
extern unsigned FUN_140d06dc0(BGSLoadGameBuffer *);

class EffectItem {
public:
  char data[16];
  class EffectSetting *pEffectSetting;
  float fRawCost;
  void *Conditions;
};
extern bool FUN_140d18e60(void *, unsigned);
extern void FUN_14006d110(EffectItem *, BGSLoadGameBuffer *);
extern void FUN_14006cda0(EffectItem *);
extern bool FUN_14006cfe0(EffectItem const *, EffectItem const *);

struct EffectArray : BSTArrayHeapAllocator, BSTArrayBase {
  EffectArray() throw() {}
  EffectItem *items() const { return static_cast<EffectItem *>(data); }
  void erase(unsigned i) {
    if (size == 1) {
      if (data) {
        FUN_14006cda0(items());
        size = 0;
      }
    } else {
      FUN_14006cda0(items() + i);
      MoveItems(data, i, i + 1, size - i - 1, sizeof(EffectItem));
      --size;
    }
  }
  ~EffectArray() throw() {
    EffectItem *item = items();
    if (item) {
      unsigned n = size;
      if (n) {
        size_t remaining = n;
        do {
          FUN_14006cda0(item++);
        } while (--remaining);
      }
      Deallocate();
      size = 0;
    }
  }
};

class EnchantmentItem : public TESForm {
public:
  EnchantmentItem() throw();
  static void *operator new(size_t n) throw() {
    return MemoryManager::Instance().Allocate(n, 0, false);
  }
  char magicData[0x98 - 0x20];
  EffectItem **effects;
  unsigned __int64 allocation;
  unsigned effectCount;
  char enchantmentData[0x100 - 0xac];
  EffectItem *effect(unsigned index) const {
    return index < effectCount ? effects[index] : 0;
  }
};
extern TESForm *FUN_140152c90(unsigned);
extern void FUN_141b10830(unsigned &, unsigned __int64, unsigned);
extern void FUN_140cddf70(BGSSaveLoadGame *, TESForm *);
extern void FUN_140cdd160(BGSSaveLoadGame *, unsigned);
extern void FUN_140d14ea0(EnchantmentItem &, const EffectArray &, bool) throw();
class TESDataHandler;
extern TESDataHandler *DAT_1458cf080;
extern bool FUN_14010e850(TESDataHandler *, TESForm *) throw();
extern BGSSaveLoadGame *DAT_145a73360;

struct SetEntry {
  TESForm *item;
  SetEntry *next;
};
struct DeleteSet {
  void *policy;
  unsigned flags, capacity, freeCount, freeIndex;
  SetEntry *sentinel;
  void *allocator;
  SetEntry *entries;
  __forceinline void remove(TESForm *form) {
    unsigned hash;
    FUN_141b10830(hash, reinterpret_cast<unsigned __int64>(form), 0);
    if (!entries)
      return;
    SetEntry *entry = entries + (hash & (capacity - 1));
    if (!entry->next)
      return;
    SetEntry *previous = 0;
    do {
      if (entry->item == form) {
        SetEntry *next = entry->next;
        if (next == sentinel) {
          if (previous)
            previous->next = sentinel;
          entry->next = 0;
        } else {
          entry->next = 0;
          memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
          next->next = 0;
        }
        ++freeCount;
        return;
      }
      previous = entry;
      entry = entry->next;
    } while (entry != sentinel);
  }
};
class BGSCreatedObjectManager {
public:
  struct CreatedMagicItemData {
    EnchantmentItem *item;
    unsigned useCount;
    CreatedMagicItemData(EnchantmentItem *e, unsigned count)
        : item(e), useCount(count) {}
  };
  struct CreatedArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Append(EnchantmentItem *item, unsigned count) {
      BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
      unsigned i =
          AddUninitialized(allocator, capacity, sizeof(CreatedMagicItemData));
      if (i != -1)
        new (static_cast<CreatedMagicItemData *>(data) + i)
            CreatedMagicItemData(item, count);
    }
  };
  void *singleton;
  CreatedArray WeaponEnchantmentsA, ArmorEnchantmentsA;
  char potionAndPoisonMaps[96];
  DeleteSet QueuedDeleteMagicItems;

protected:
  void LoadEnchantment(BGSLoadGameBuffer *, bool) throw();
};
extern unsigned FUN_140d162a0(BGSCreatedObjectManager::CreatedArray *,
                              EnchantmentItem *, unsigned) throw();

// src: PC_PDB_2019 0x140d150b0
void BGSCreatedObjectManager::LoadEnchantment(
    BGSLoadGameBuffer *apLoadGameBuffer, bool abWeapon) throw() {
  unsigned iid = 0, uiusecount = 0;
  EffectArray effectdataA;
  FUN_140d06bc0(apLoadGameBuffer, iid);
  FUN_140d06e20(apLoadGameBuffer, &uiusecount, sizeof(uiusecount),
                sizeof(uiusecount));
  unsigned count = FUN_140d06dc0(apLoadGameBuffer);
  FUN_140d18e60(&effectdataA, count);
  for (unsigned i = 0; i < count; ++i) {
    FUN_14006d110(effectdataA.items() + i, apLoadGameBuffer);
    if (!effectdataA.items()[i].pEffectSetting) {
      effectdataA.erase(i);
      --i;
      --count;
    }
  }
  TESForm *form = FUN_140152c90(iid);
  if (form) {
    if (form->cFormType == 0x18) {
      EnchantmentItem *enchantment = static_cast<EnchantmentItem *>(form);
      if (effectdataA.size == enchantment->effectCount) {
        bool equal = true;
        for (unsigned i = 0; i < effectdataA.size && equal; ++i)
          equal =
              !FUN_14006cfe0(effectdataA.items() + i, enchantment->effect(i));
        if (equal) {
          QueuedDeleteMagicItems.remove(enchantment);
          if (abWeapon)
            FUN_140d162a0(&WeaponEnchantmentsA, enchantment, uiusecount);
          else
            FUN_140d162a0(&ArmorEnchantmentsA, enchantment, uiusecount);
          return;
        }
      }
    }
    FUN_140cddf70(DAT_145a73360, form);
  }
  FUN_140cdd160(DAT_145a73360, iid);
  EnchantmentItem *enchantment = new EnchantmentItem;
  FUN_140d14ea0(*enchantment, effectdataA, abWeapon);
  FUN_14010e850(DAT_1458cf080, enchantment);
  enchantment->SetFormID(iid, true);
  if (abWeapon)
    WeaponEnchantmentsA.Append(enchantment, uiusecount);
  else
    ArmorEnchantmentsA.Append(enchantment, uiusecount);
}
}   // namespace f4m_140d150b0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
