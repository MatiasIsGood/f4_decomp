// src/f4staging/f4blk_140b20000_0_f4_mbsscraparray-bstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "TESForm.h"

// @f4 0x140b20c30
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140b20c30 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
struct Reward {
  TESForm *object;
  unsigned count;
};
struct Entry {
  unsigned handle;
  char data[28];
};
struct Mapping {
  unsigned formID, recipeID;
  void *next;
};
struct MapIterator {
  Mapping *current, *end;
  MapIterator(Mapping *p = 0, Mapping *e = 0) : current(p), end(e) {}
  MapIterator(const MapIterator &o) : current(o.current), end(o.end) {}
  static bool occupiedOrEnd(Mapping *entry, Mapping *limit) {
    return entry >= limit || entry->next != 0;
  }
  void skipEmpty() {
    while (!occupiedOrEnd(current, end))
      ++current;
  }
  void advance() {
    do {
      ++current;
    } while (current < end && !current->next);
  }
};
struct ScrapMap {
  unsigned flags[3], capacity, freeCount, lastFree;
  Mapping *sentinel;
  void *allocator;
  Mapping *entries;
  Mapping *end() const { return entries ? entries + capacity : 0; }
  template <class V> void visit(V v) const {
    MapIterator iter = begin();
    Mapping *last = end();
    int state = 1;
    while (iter.current != last && state == 1) {
      state = v(iter.current->formID, iter.current->recipeID);
      iter.advance();
    }
  }
  MapIterator begin() const {
    MapIterator it;
    if (entries) {
      it.current = entries;
      it.end = entries + capacity;
      it.skipEmpty();
    }
    return MapIterator(it);
  }
};

struct BSTArrayIteratorBase {
  ~BSTArrayIteratorBase() {}
};
template <class T> struct ArrayIterator : BSTArrayIteratorBase {
  T *ptr;
  ArrayIterator(T *p) : ptr(p) {}
  ArrayIterator(const ArrayIterator &rhs) : ptr(rhs.ptr) {}
  T &operator*() const { return *ptr; }
  void operator++() { ++ptr; }
  bool operator!=(const ArrayIterator &rhs) const { return ptr != rhs.ptr; }
};

class BGSInventoryItem {
public:
  TESForm *object;
};
struct ScrapArray : BSTArray<Reward, BSScrapArrayAllocator> {
  ScrapArray() {
    InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), 32,
                   sizeof(Reward));
  }
  ~ScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  __forceinline Reward *begin() {
    Reward *buffer = static_cast<Reward *>(data);
    if (!size)
      buffer = 0;
    return buffer;
  }
  __forceinline Reward *end() {
    if (size == 0)
      return 0;
    return static_cast<Reward *>(data) + size;
  }
};
struct RewardArray : BSTArray<Reward, BSTArrayHeapAllocator> {
  __forceinline bool empty() const { return size == 0; }
  __forceinline Reward *begin() {
    return empty() ? 0 : static_cast<Reward *>(data);
  }
  __forceinline Reward *end() {
    return empty() ? 0 : static_cast<Reward *>(data) + size;
  }
  __forceinline void add(TESForm *obj, unsigned count) {
    unsigned i =
        AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this),
                         capacity, sizeof(Reward));
    if (i != ~0u) {
      Reward *slot = static_cast<Reward *>(data) + i;
      if (slot) {
        slot->object = obj;
        slot->count = count;
      }
    }
  }
};
struct ListForm : TESForm {
  BSTArray<TESForm *, BSTArrayHeapAllocator> forms;
  TESForm **begin() {
    if (!forms.size)
      return 0;
    return static_cast<TESForm **>(forms.data);
  }
  TESForm **end() {
    if (!forms.size)
      return 0;
    return static_cast<TESForm **>(forms.data) + forms.size;
  }
  template <class V> void visit(V v) {
    for (ArrayIterator<TESForm *> it(begin()), last(end()); it != last; ++it)
      if (!v(*it))
        break;
  }
};
struct Recipe : TESForm {
  char itemData[0x50 - sizeof(TESForm)];
  void *components;
};
struct Component : TESForm {
  char data[0x98 - sizeof(TESForm)];
  TESForm *scrap;
};
class ExamineMenu;
class BGSInventoryInterface {
public:
  BGSInventoryItem const *
  RequestInventoryItem(unsigned const &arHandleID) const;
};
extern BGSInventoryInterface *DAT_1458d4980;
extern unsigned DAT_145a66bb0;
extern TESForm *FUN_140152c90(unsigned);
namespace GamePlayFormulas {
unsigned GetAdjustedScrapCount(const TESForm &arRewardItem,
                               unsigned aOriginalCount, bool aBuildable,
                               bool aMiscItem);
}
struct Collector {
  ScrapArray &array;
};
struct RecipeVisitor {
  Collector &collector;
};
struct StackVisitor {
  bool &done;
  RecipeVisitor &visit;
};
struct ModVisitor {
  StackVisitor &visit;
};
extern void FUN_140b2d180(void *, ModVisitor *);
extern void FUN_140b2dbd0(RecipeVisitor *, void *);
struct MatchForm {
  const BGSInventoryItem *&item;
  bool &found;
  unsigned &id;
  const unsigned &recipe;
  bool operator()(TESForm *form) const {
    if (form->GetFormID() == item->object->GetFormID()) {
      found = true;
      id = recipe;
    }
    return !found;
  }
};
struct RecipeSearch {
  const BGSInventoryItem *&item;
  bool &found;
  unsigned &id;
  int operator()(unsigned key, unsigned recipe) const {
    ListForm *list = static_cast<ListForm *>(FUN_140152c90(key));
    MatchForm matches = {item, found, id, recipe};
    list->visit(matches);
    return found ? 0 : 1;
  }
};
class ExamineMenu {
  struct Methods {
    void *earlier[38];
    void *(*getWeapon)(ExamineMenu *);
  };
  Methods *methods;
  char menu[0x3d0 - 8];
  Entry *entries;
  char allocation[8];
  unsigned entryCount;
  unsigned itemListFlags;
  bool invalid;
  char inventoryState[0x3f8 - 0x3e9];
  ScrapMap ScrappableItemsMap;
  RewardArray ScrappingArrayA;

  __forceinline void mergeReward(TESForm *obj, unsigned count) {
    RewardArray &rewards = ScrappingArrayA;
    for (Reward *slot = rewards.begin(), *last = rewards.end(); slot != last;
         ++slot) {
      if (slot->object == obj) {
        slot->count += count;
        return;
      }
    }
    ScrappingArrayA.add(obj, count);
  }

protected:
  int GetSelectedIndex() const;
  void BuildWeaponScrappingArray();
};
// src: PC_PDB_2019 0x140b20c30
void ExamineMenu::BuildWeaponScrappingArray() {
  ScrapArray localscrapA;
  Collector addtolocalscrapfunc = {localscrapA};
  if (void *weapon = methods->getWeapon(this)) {
    RecipeVisitor recipe = {addtolocalscrapfunc};
    bool done = false;
    StackVisitor stack = {done, recipe};
    ModVisitor visitor = {stack};
    FUN_140b2d180(weapon, &visitor);
  }
  int index = GetSelectedIndex();
  const unsigned &handle =
      !invalid && index >= 0 && static_cast<unsigned>(index) < entryCount
          ? entries[static_cast<unsigned>(index)].handle
          : DAT_145a66bb0;
  const BGSInventoryItem *item = DAT_1458d4980->RequestInventoryItem(handle);
  if (item) {
    unsigned id = 0;
    bool found = false;
    RecipeSearch search = {item, found, id};
    ScrappableItemsMap.visit(search);
    if (found) {
      TESForm *form = FUN_140152c90(id);
      if (form && form->cFormType == 0x8f) {
        RecipeVisitor recipe = {addtolocalscrapfunc};
        FUN_140b2dbd0(&recipe, static_cast<Recipe *>(form)->components);
      }
    }
  }
  RewardArray &rewards = ScrappingArrayA;
  if (rewards.data) {
    rewards.Deallocate();
    rewards.size = 0;
  }
  for (ArrayIterator<Reward> pos(localscrapA.begin()), end(localscrapA.end());
       pos != end; ++pos) {
    Reward *it = &*pos;
    unsigned count = GamePlayFormulas::GetAdjustedScrapCount(
        *it->object, it->count, true, false);
    TESForm *obj = it->object->IsBoundObject() ? it->object : 0;
    if (it->object->cFormType == 8 &&
        static_cast<Component *>(it->object)->scrap)
      obj = static_cast<Component *>(it->object)->scrap;
    if (obj && count) {
      mergeReward(obj, count);
    }
  }
}
}   // namespace f4m_140b20c30
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
