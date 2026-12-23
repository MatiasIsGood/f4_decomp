// src/f4staging/f4blk_140510000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140515f60
namespace f4m_140515f60 {
// src: modding community types for inventory stacks, forms and armor add-ons.
struct TESForm;
struct FormMethods {
  void *formOperations[57];
  unsigned (*editorIDLength)(const TESForm *);
  const char *(*editorID)(const TESForm *);
};
enum FormType { ArmorForm = 0x1d, WeaponForm = 0x2b };
struct TESForm {
  FormMethods *methods;
  void *sourceFiles;
  unsigned formFlags;
  unsigned id;
  unsigned short inGameFormFlags;
  unsigned char type;
  FormType getType() const { return static_cast<FormType>(type); }
};
struct ArmorAddon {
  unsigned short index;
  TESForm *addon;
};
struct ArmorAddonArray : BSTArrayHeapAllocator, BSTArrayBase {
  const ArmorAddon &operator[](unsigned i) const {
    return static_cast<const ArmorAddon *>(data)[i];
  }
};
struct TESObjectARMO : TESForm {
  char armorComponents[0x2a8 - sizeof(TESForm)];
  ArmorAddonArray modelArray;
};
struct TBO_InstanceData {
  virtual ~TBO_InstanceData();
  long references;
};
struct ExtraDataList;
struct StackMethods;
struct InventoryStack {
  StackMethods *methods;
  unsigned references;
  InventoryStack *nextStack;
  ExtraDataList *extra;
};
extern TBO_InstanceData *FUN_14008a430(ExtraDataList *);
struct BGSObjectInstance {
  TESForm *base;
  TBO_InstanceData *data;
  void FUN_1402f7b50(TESForm *, TBO_InstanceData *);
  BGSObjectInstance(TESForm *object, ExtraDataList *extra) {
    FUN_1402f7b50(object, FUN_14008a430(extra));
  }
  ~BGSObjectInstance() {
    TBO_InstanceData *held = data;
    if (held && !_InterlockedDecrement(&held->references))
      delete held;
  }
};
struct Actor;
extern bool FUN_140d8eb70(Actor *, const BGSObjectInstance &, bool) throw();
struct BGSInventoryItem;
struct WornLabels {
  BGSInventoryItem *entry;
  char *buffer;
};
struct InventoryReport {
  const char *outfit;
  unsigned short outfitLength, outfitCapacity;
  Actor *actor;
  int detail;
};
struct Console {
  void FUN_141262e90(const char *, ...);
};
extern Console *DAT_1458e0ae0;
extern const char *FUN_1401599b0(TESForm *);
struct BGSInventoryItem {
  TESForm *object;
  InventoryStack *stack;
  void FUN_1405147f0(InventoryReport *);
  void FUN_140514d30(WornLabels &);
  bool FUN_1401a7c00(unsigned);
  unsigned FUN_1401a61d0();
  const char *name() const throw() {
    return object->methods->editorIDLength(object)
               ? object->methods->editorID(object)
               : FUN_1401599b0(object);
  }
};

struct InventoryLine {
  const char *equipment;
  const char *name;
  Console *console;
  const char *outfit;
  unsigned id;
  const char *lock;
  InventoryLine(InventoryReport *report, BGSInventoryItem *entry,
                const char *displayName, const char *equip) throw() {
    equipment = equip;
    name = displayName;
    console = DAT_1458e0ae0;
    outfit = report->outfit ? report->outfit : "";
    id = entry->object->id;
    lock = entry->FUN_1401a7c00(3) ? " - LOCKED" : "";
  }
  void print(BGSInventoryItem *entry, const char *prefix, const char *label,
             const char *worn) const {
    console->FUN_141262e90("%u - %s (%08X) %s%s%s%s%s", entry->FUN_1401a61d0(),
                           name, id, prefix, label, worn, outfit, lock);
  }
  void printWeapon(BGSInventoryItem *entry, const char *prefix,
                   const char *label, const char *worn) const throw() {
    console->FUN_141262e90("%u - %s (%08X) %s%s%s%s%s%s",
                           entry->FUN_1401a61d0(), name, id, prefix, label,
                           worn, equipment, outfit, lock);
  }
};
int FUN_140515f60(InventoryReport *report, BGSInventoryItem *entry) {
  if (entry->object) {
    entry->FUN_1405147f0(report);
    char worn[260] = {};
    char label[16] = {};
    char prefix[8] = {};
    WornLabels labels = {entry, worn};
    entry->FUN_140514d30(labels);
    TESForm *base = entry->object;
    switch (base->getType()) {
    case ArmorForm: {
      InventoryLine(report, entry, entry->name(), 0)
          .print(entry, prefix, label, worn);
      TESObjectARMO *armor = static_cast<TESObjectARMO *>(entry->object);
      if (armor && report->detail > 0) {
        for (unsigned i = 0; i < armor->modelArray.size; ++i) {
          TESForm *part = armor->modelArray[i].addon;
          if (part) {
            const char *id = part->methods->editorIDLength(part)
                                 ? part->methods->editorID(part)
                                 : "BAD EDITOR ID";
            DAT_1458e0ae0->FUN_141262e90("  ---> %s (%08X)", id, part->id);
          }
        }
      }
      break;
    }
    case WeaponForm: {
      // Keep the instance data alive until the line has been printed.
      InventoryLine(
          report, entry, entry->name(),
          report->actor &&
                  !FUN_140d8eb70(report->actor,
                                 BGSObjectInstance(base, entry->stack->extra),
                                 true)
              ? " [CANNOT EQUIP]"
              : "")
          .printWeapon(entry, prefix, label, worn);
      break;
    }
    default: {
      InventoryLine(report, entry, entry->name(), 0)
          .print(entry, prefix, label, worn);
      break;
    }
    }
  }
  return 1;
}
}   // namespace f4m_140515f60
