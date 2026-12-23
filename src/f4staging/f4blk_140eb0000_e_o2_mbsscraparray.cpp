// src/f4staging/f4blk_140eb0000_e_o2_mbsscraparray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "TESForm.h"

// @f4 0x140ebe2a0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
namespace f4m_140ebe2a0 {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
class TESObjectCELL : public TESForm {
public:
  bool TestFlag(unsigned bit) const { return (iFormFlags >> bit) & 1; }
};
class TESObjectREFR;
class TESWorldSpace;
class ExteriorCellLoader;
struct TES {
  char grids[0x58];
  TESObjectCELL *pInteriorCell;
  TESObjectCELL **pInteriorBuffer;
  char loadingState[0xc5 - 0x68];
  bool bRunningCellTests, bRunningCellTests2;
};
class PlayerCharacter {
  char referenceData[0xb8];
  TESObjectCELL *pParentCell;
  char playerData[0xe00 - 0xc0];
  unsigned char playerFlags;

protected:
  void PreloadLinkedAreas() throw();
};
struct BSReadWriteLock {
  unsigned state[2];
};
struct LoadedReferenceMap {
  BSReadWriteLock Lock;
  struct {
    void *allocator;
    char table;
  } ReferenceMap;
};
struct BGSLoadedReferenceCollection {
  char lists[0x150];
  LoadedReferenceMap TeleportDoorMap;
};
extern BGSLoadedReferenceCollection *DAT_1459d64c8;
extern TES *DAT_145aa4288;
extern ExteriorCellLoader *DAT_1459d66b0;
extern bool DAT_143795c18;
extern float DAT_143795c00;
extern unsigned FUN_1409dcc40(LoadedReferenceMap *) throw();
extern void FUN_141b10930(void *) throw();
extern void FUN_141b10bf0(void *) throw();
extern unsigned FUN_1400fcf10(const TES *) throw();
extern void FUN_1400fbd00(TES *, TESObjectCELL *) throw();
extern TESWorldSpace *FUN_1400f7a80(const TES *) throw();
extern void FUN_140392290(ExteriorCellLoader *) throw();
extern bool FUN_1400f69f0(TES *) throw();
extern void FUN_141b10d00(BSTArrayBase *) throw();
extern void FUN_141b10fc0(BSTArrayBase *) throw();
extern bool FUN_141b10d50(BSTArrayBase *, void *, unsigned, unsigned) throw();
extern const void *DAT_142c49db8[];
template <class T> struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
  BSScrapArray(unsigned capacity) {
    FUN_141b10d00(this);
    struct Functor {
      const void **vtable;
      BSScrapArrayAllocator *allocator;
    };
    Functor allocator = {DAT_142c49db8, this};
    FUN_141b10d50(this, &allocator, capacity, sizeof(T));
  }
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
    FUN_141b10fc0(this);
  }
  struct IteratorBase {};
  struct Iterator : IteratorBase {
    T *p;
    explicit Iterator(T *cursor) : p(cursor) {}
    T &operator*() const { return *p; }
    bool operator!=(const Iterator &rhs) const { return p != rhs.p; }
    void operator++() { ++p; }
  };
  bool empty() const { return size == 0; }
  Iterator begin() { return Iterator(empty() ? 0 : static_cast<T *>(data)); }
  Iterator end() {
    return Iterator(empty() ? 0 : static_cast<T *>(data) + size);
  }
  int Find(T value) {
    int found = -1;
    unsigned i = 0;
    if (size) {
      T *items = static_cast<T *>(data);
      for (; i < size && found == -1; ++i, ++items)
        if (*items == value)
          found = i;
    }
    return found;
  }
};
struct CollectDoors {
  float &fmaxdistsq;
  BSScrapArray<TESObjectREFR *> &doorA;
};
struct HandleCell {
  BSScrapArray<TESObjectCELL *> &cellA;
  unsigned &uiintindex;
  unsigned &uimaxints;
};
struct HandleDoor {
  bool &bqueuedexterior;
  HandleCell &handleCellFunc;
};
extern void FUN_140ed0340(void *, CollectDoors &) throw();
extern void FUN_140ec5440(HandleCell *, TESObjectCELL *) throw();
extern int FUN_140ec5570(HandleDoor *, TESObjectREFR *) throw();

// src: PC_PDB_2019 0x140ebe2a0
void PlayerCharacter::PreloadLinkedAreas() throw() {
  if (!DAT_143795c18 || (playerFlags & 0x10) || !pParentCell ||
      pParentCell->TestFlag(4) || DAT_145aa4288->bRunningCellTests ||
      DAT_145aa4288->bRunningCellTests2)
    return;
  LoadedReferenceMap &doors = DAT_1459d64c8->TeleportDoorMap;
  bool foundDoors = false;
  unsigned count = FUN_1409dcc40(&doors);
  if (count) {
    BSScrapArray<TESObjectREFR *> doorA(count);
    float fmaxdistsq = DAT_143795c00 * DAT_143795c00;
    {
      CollectDoors collect = {fmaxdistsq, doorA};
      LoadedReferenceMap *lock = &doors;
      FUN_141b10930(lock);
      FUN_140ed0340(&doors.ReferenceMap.table, collect);
      if (lock)
        FUN_141b10bf0(lock);
    }
    if (doorA.size) {
      foundDoors = true;
      bool bqueuedexterior = !DAT_145aa4288->pInteriorCell;
      unsigned uimaxints = FUN_1400fcf10(DAT_145aa4288);
      unsigned uiintindex = 0;
      BSScrapArray<TESObjectCELL *> cellA(uimaxints);
      HandleCell handleCellFunc = {cellA, uiintindex, uimaxints};
      FUN_140ec5440(&handleCellFunc, DAT_145aa4288->pInteriorCell);
      {
        HandleDoor handleDoor = {bqueuedexterior, handleCellFunc};
        for (auto it = doorA.begin(), last = doorA.end(); it != last; ++it)
          if (FUN_140ec5570(&handleDoor, *it) != 1)
            break;
      }
      if (uiintindex < uimaxints) {
        for (unsigned i = 0; i < uimaxints; ++i) {
          TESObjectCELL *cell = DAT_145aa4288->pInteriorBuffer[i];
          if (cell && cellA.Find(cell) == -1) {
            FUN_1400fbd00(DAT_145aa4288, cell);
            --i;
          }
        }
      }
    }
  }
  if (!foundDoors) {
    if (DAT_145aa4288->pInteriorCell && FUN_1400f7a80(DAT_145aa4288)) {
      FUN_140392290(DAT_1459d66b0);
      FUN_1400f69f0(DAT_145aa4288);
    }
    unsigned i = 0;
    while (TESObjectCELL *cell = DAT_145aa4288->pInteriorBuffer[i]) {
      if (cell != DAT_145aa4288->pInteriorCell)
        FUN_1400fbd00(DAT_145aa4288, cell);
      else
        ++i;
    }
  }
}
}   // namespace f4m_140ebe2a0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
