#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "TESObjectREFR.h"
#include "BSTArray_inst.h"
#include "BSReadWriteLock.h"
#include <string.h>
namespace Scaleform { namespace GFx { class Movie; class Value; } }
using Scaleform::GFx::Movie;
using Scaleform::GFx::Value;
class TESContainer;
class TESBoundObject : public TESForm {};
struct BGSInventoryItem;
class FavoritesManager;
extern FavoritesManager* DAT_145a5fc90;
extern bool FUN_141270710(const FavoritesManager*, const TESBoundObject*) throw(); // Q14: non-throwing inventory operation.
extern void FUN_1412704b0(FavoritesManager*, const TESBoundObject*) throw(); // Q14: non-throwing inventory operation.
extern void FUN_14210ebf0(Movie*) throw(); // Q14: non-throwing inventory operation.
extern void FUN_142107210(Movie*) throw(); // Q14: non-throwing inventory operation.
extern void FUN_141b10930(BSReadWriteLock *self) throw(); // Q14: non-throwing inventory operation.
extern void FUN_141b10bf0(BSReadWriteLock *self) throw(); // Q14: non-throwing inventory operation.
extern TESContainer *FUN_1404011f0(TESObjectREFR const *self) throw(); // Q14: non-throwing inventory operation.
extern BGSInventoryItem &FUN_1401a5f80() throw(); // Q14: non-throwing inventory operation.
class TESFullName { public: static const char* GetFullName(const TESForm*); };

struct BGSInventoryItem {
  TESBoundObject *object;
  void *stack;
};

class BGSInventoryList {
public:
  unsigned char eventSource[0x58];
  BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;
  float fCachedWeight;
  unsigned hOwner;
  BSReadWriteLock RWLock;
  bool empty() const { return DataA.size == 0; }
  BGSInventoryItem* begin() const { return empty() ? 0 : static_cast<BGSInventoryItem*>(DataA.data); }
  BGSInventoryItem* end() const { return empty() ? 0 : static_cast<BGSInventoryItem*>(DataA.data) + DataA.size; }
};

struct ItemIter {
  BGSInventoryItem *p;
  ItemIter(BGSInventoryItem *q) : p(q) {}
  BGSInventoryItem &operator*() const { return *p; }
  ItemIter &operator++() { ++p; return *this; }
  bool operator!=(BGSInventoryItem *e) const { return p != e; }
};

struct ReadLock {
  BSReadWriteLock *lock;
  explicit ReadLock(BSReadWriteLock *l) : lock(l) { FUN_141b10930(lock); }
  ~ReadLock() {
    if (lock)
      FUN_141b10bf0(lock);
  }
};

struct ModChoiceData {
  void* pMod;
  void* pRecipe;
  void* pRequiredItems;
  unsigned char perksAndRank[0x20];
};
class WorkbenchMenuBase {
public:
  unsigned char menuState[0x40];
  Movie* movie;
  unsigned char menuData[0x98];
  TESObjectREFR* spSharedContainerRef;
  unsigned char containersAndModels[0x168];
  BGSInventoryList OptimizedAutoBuildInv;
  ModChoiceData* ModChoiceArray;
  unsigned char modChoiceAllocation[0x10];
  unsigned uiModChoiceIndex;
};
class ExamineMenu : public WorkbenchMenuBase {};
extern bool FUN_140beb170(WorkbenchMenuBase *self, void *requiredItems,
                          BGSInventoryList const &list, void *outItems) throw(); // Q14: non-throwing inventory operation.
extern int FUN_140b2f8f0(void *self, BGSInventoryItem const &item) throw(); // Q14: non-throwing inventory operation.
struct ModContainerVisit {
  BGSInventoryItem &scratch;
  void *inner;
};
extern void FUN_140b2b4d0(TESContainer *container, ModContainerVisit *visitor) throw(); // Q14: non-throwing inventory operation.

struct ScrapTuples : BSScrapArrayAllocator, BSTArrayBase {
  ~ScrapTuples() throw() { // Q14: non-throwing inventory operation.
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};

struct MiscItemFinder {
  ScrapTuples outItems;
  TESBoundObject *component;
  Value *outArray;
  Movie *movie;
  uint32_t total;
  uint32_t accountedFor;
  MiscItemFinder(ExamineMenu &arExamineMenu, TESBoundObject *apIngredient, Value *apOutArray,
                 Movie &arUIMovie, unsigned auiCount, void *apRequiredItems,
                 const BGSInventoryList &arOptimizedList) {
    Movie *m = &arUIMovie;
    component = apIngredient;
    outArray = apOutArray;
    if (m)
      FUN_14210ebf0(m);
    movie = m;
    total = auiCount;
    accountedFor = 0;
    FUN_140beb170(&arExamineMenu, apRequiredItems, arOptimizedList, &outItems);
  }
  ~MiscItemFinder() {
    if (movie)
      FUN_142107210(movie);
  }
};

struct lambda_5ebabcdff3c73801d9e6f0f7cf481b40 {
  ExamineMenu *menu;
  Value *outArray;
  unsigned &count;
  const unsigned &flags;
  int operator()(TESForm *apForm, unsigned auiCount) const;
};

// src: PC_PDB_2019 0x140b22850
int lambda_5ebabcdff3c73801d9e6f0f7cf481b40::operator()(TESForm *apForm, unsigned auiCount) const {
  if (apForm->IsBoundObject()) {
    TESBoundObject *ingredient = static_cast<TESBoundObject*>(apForm);
    const char *name = TESFullName::GetFullName(ingredient);
    if (strlen(name)) {
      MiscItemFinder invfunc(*menu, ingredient, outArray, *menu->movie, count++,
                             menu->ModChoiceArray[menu->uiModChoiceIndex].pRequiredItems, menu->OptimizedAutoBuildInv);
      BGSInventoryList *list = menu->spSharedContainerRef->pInventoryList;
      if (list) {
        ReadLock lock(&list->RWLock);
        ItemIter it(list->begin());
        BGSInventoryItem *end = list->end();
        for (; it != end; ++it) {
          if (FUN_140b2f8f0(&invfunc, *it) != 1)
            break;
        }
      } else {
        TESContainer *cont = FUN_1404011f0(menu->spSharedContainerRef);
        if (cont) {
          ModContainerVisit visit = {FUN_1401a5f80(), &invfunc};
          FUN_140b2b4d0(cont, &visit);
        }
      }
      if (flags & 2) {
        if (!FUN_141270710(DAT_145a5fc90, ingredient) && invfunc.accountedFor < auiCount)
          FUN_1412704b0(DAT_145a5fc90, ingredient);
      } else if ((flags & 1) && FUN_141270710(DAT_145a5fc90, ingredient)) {
        FUN_1412704b0(DAT_145a5fc90, ingredient);
      }
    }
  }
  return 1;
}
