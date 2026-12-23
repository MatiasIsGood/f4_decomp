// src/f4staging/f4blk_140bf0000_b_o2_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x140bfbbe0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_140bfbbe0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

namespace nsInventory3DManager {
class NewInventoryMenuItemLoadTask {
public:
  virtual ~NewInventoryMenuItemLoadTask();
  char pad8[0x30 - 8];
  long iRefCount;
  char pad34[0xd0 - 0x34];
  void *pModel;
  char padD8[0xe8 - 0xd8];
  unsigned uiCount;
};
}

template <class T> class NiPointer {
public:
  T *pObject;
  ~NiPointer() {
    T *pTask = pObject;
    if (pTask && _InterlockedDecrement(&pTask->iRefCount) == 0)
      delete pTask;
  }
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }
};

template <class K, class V> struct BSTTuple {
  K first;
  V second;
};

typedef BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3> LoadTaskItem;

template <class T, class Allocator> class BSTArray;

template <>
class BSTArray<LoadTaskItem, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  LoadTaskItem *entries() const { return static_cast<LoadTaskItem *>(data); }
  void Remove(unsigned int aiIndex, unsigned int aiHowMany);
};
typedef BSTArray<LoadTaskItem, BSTArrayHeapAllocator> LoadTaskList;

struct LoadTaskIterator {
  LoadTaskItem *entry;
  LoadTaskIterator(LoadTaskList &list, unsigned index) {
    entry = !list.size ? 0 : list.entries() + index;
  }
  LoadTaskIterator(const LoadTaskIterator &other) : entry(other.entry) {}
  ~LoadTaskIterator() {}
  LoadTaskIterator &operator=(const LoadTaskIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const LoadTaskIterator &other) const { return entry != other.entry; }
};

// the comparison lambda passed to Find (no captures)
struct SameTaskLambda {};
extern unsigned FUN_140bfc1f0(const LoadTaskList &arArray, const LoadTaskItem &arValue, unsigned aiStartIndex,
                              const SameTaskLambda &arFunctor);

enum VisitAction { Stop, Continue };

// the removal lambda: captures the new list by reference
struct RemoveStaleTaskLambda {
  LoadTaskList &arNewList;
  VisitAction operator()(LoadTaskItem &arItem, bool &arRemove) const {
    SameTaskLambda sameTask;
    unsigned uiIndex = FUN_140bfc1f0(arNewList, arItem, 0, sameTask);
    if (uiIndex != 0xffffffff && arItem.first && arItem.first->pModel) {
      const LoadTaskItem &arNewItem = arNewList.entries()[uiIndex];
      arItem.first->uiCount = arNewItem.first->uiCount;
      arItem.second = arNewItem.second;
      arRemove = false;
    } else {
      arRemove = true;
    }
    return Continue;
  }
};

// src: PC_PDB_2019 0x140bfbbe0
// BSTArray<BSTTuple<NiPointer<NewInventoryMenuItemLoadTask>,NiPoint3>>::ConditionalRemove<lambda>
void FUN_140bfbbe0(LoadTaskList *self, const RemoveStaleTaskLambda &aFunctor, bool abRemoveFast) {
  LoadTaskList &list = *self;
  VisitAction action = Continue;
  LoadTaskIterator curr(list, 0u);
  while (curr != LoadTaskIterator(list, list.size) && action == Continue) {
    bool remove;
    action = aFunctor(*curr.entry, remove);
    if (remove) {
      if (abRemoveFast) {
        LoadTaskItem *entries = list.entries();
        unsigned index = static_cast<unsigned>(curr.entry - entries);
        unsigned remaining = list.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        entries[index].~LoadTaskItem();
        list.MoveItems(list.data, index, list.size - moved, moved, sizeof(LoadTaskItem));
        --list.size;
        curr = LoadTaskIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(curr.entry - list.entries());
        list.Remove(index, 1);
        curr = LoadTaskIterator(list, index);
      }
    } else {
      ++curr.entry;
    }
  }
}
}   // namespace f4m_140bfbbe0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
