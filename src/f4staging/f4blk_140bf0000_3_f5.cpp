// src/f4staging/f4blk_140bf0000_3_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <math.h>

// @f4 0x140bf3410
namespace f4m_140bf3410 {
namespace Scaleform {
namespace GFx {
class ObjectInterface;
class Value;
bool FUN_1420b1d20(ObjectInterface *self, void *data, Value *result,
                   const char *name, const Value *args, size_t argCount,
                   bool isDisplayObject);
void FUN_1420b9c80(ObjectInterface *self, Value *value, void *data);

class Value {
public:
  enum ValueType {
    VT_Undefined = 0,
    VT_UInt = 4,
    VT_DisplayObject = 10,
    VTC_TypeMask = 0x8f
  };
  union ValueUnion {
    uint32_t UValue;
    void *pData;
  };

  Value(uint32_t value) : pObjectInterface(0), Type(VT_UInt) {
    mValue.UValue = value;
  }
  ~Value() {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Undefined;
  }
  bool IsManagedValue() const {
    return ((static_cast<uint32_t>(Type) >> 6) & 1) != 0;
  }
  bool IsDisplayObject() const {
    return (Type & VTC_TypeMask) == VT_DisplayObject;
  }
  void ReleaseManagedValue() {
    FUN_1420b9c80(pObjectInterface, this, mValue.pData);
    pObjectInterface = 0;
  }
  bool Invoke(const char *name, Value *result, const Value *args,
              size_t argCount) {
    return FUN_1420b1d20(pObjectInterface, mValue.pData, result, name, args,
                         argCount, IsDisplayObject());
  }

  ObjectInterface *pObjectInterface;
  ValueType Type;
  ValueUnion mValue;
  uint64_t DataAux;
};
} // namespace GFx
} // namespace Scaleform
using Scaleform::GFx::Value;

class TESForm {
public:
  char pad00[0x14];
  unsigned formID;
};
class TESBoundObject;
class TESObjectREFR;

class NiAVObject;
class NiNode {
public:
  virtual void Unk_00();
  virtual void Unk_01();
  virtual void Unk_02();
  virtual void Unk_03();
  virtual void Unk_04();
  virtual void Unk_05();
  virtual void Unk_06();
  virtual void Unk_07();
  virtual void Unk_08();
  virtual void Unk_09();
  virtual void Unk_0a();
  virtual void Unk_0b();
  virtual void Unk_0c();
  virtual void Unk_0d();
  virtual void Unk_0e();
  virtual void Unk_0f();
  virtual void Unk_10();
  virtual void Unk_11();
  virtual void Unk_12();
  virtual void Unk_13();
  virtual void Unk_14();
  virtual void Unk_15();
  virtual void Unk_16();
  virtual void Unk_17();
  virtual void Unk_18();
  virtual void Unk_19();
  virtual void Unk_1a();
  virtual void Unk_1b();
  virtual void Unk_1c();
  virtual void Unk_1d();
  virtual void Unk_1e();
  virtual void Unk_1f();
  virtual void Unk_20();
  virtual void Unk_21();
  virtual void Unk_22();
  virtual void Unk_23();
  virtual void Unk_24();
  virtual void Unk_25();
  virtual void Unk_26();
  virtual void Unk_27();
  virtual void Unk_28();
  virtual void Unk_29();
  virtual void Unk_2a();
  virtual void Unk_2b();
  virtual void Unk_2c();
  virtual void Unk_2d();
  virtual void Unk_2e();
  virtual void Unk_2f();
  virtual void Unk_30();
  virtual void Unk_31();
  virtual void Unk_32();
  virtual void Unk_33();
  virtual void Unk_34();
  virtual void Unk_35();
  virtual void Unk_36();
  virtual void Unk_37();
  virtual void Unk_38();
  virtual void Unk_39();
  virtual void AttachChild(NiAVObject *child, bool firstAvail);
};
extern void FUN_141b98df0(NiNode *self);

struct WorkshopMenuGeometry {
  char pad00[0x28];
  NiNode *spRoot;
};

namespace nsInventory3DManager {
class NewInventoryMenuItemLoadTask {
public:
  virtual ~NewInventoryMenuItemLoadTask();
  char pad08[0x28];
  long refCount;
  char pad34[0x9c];
  TESForm *pForm;
  char padd8[0x14];
  unsigned uniqueID;
};
} // namespace nsInventory3DManager
typedef nsInventory3DManager::NewInventoryMenuItemLoadTask LoadTask;

template <class T> class NiPointer {
public:
  ~NiPointer() {
    T *p = ptr;
    if (p) {
      if (_InterlockedDecrement(&p->refCount) == 0)
        delete p;
    }
  }
  T *operator->() const { return ptr; }
  T *ptr;
};

template <class First, class Second> struct BSTTuple {
  First first;
  Second second;
};
typedef BSTTuple<NiPointer<LoadTask>, NiPoint3> LoadEntry;

struct __declspec(align(16)) BaseLoadedInventoryModel {
  BaseLoadedInventoryModel(const BaseLoadedInventoryModel &);
  ~BaseLoadedInventoryModel();
  TESForm *pForm;
  TESBoundObject *pBoundObj;
  NiAVObject *sp3D;
  char pad18[0x28];
};
struct DisplayItemModel : BaseLoadedInventoryModel {
  float fItemRotation;
  unsigned uiUniqueID;
  unsigned short usColumn;
  unsigned short us4a;
  unsigned short usRow;
};
typedef BSTTuple<DisplayItemModel, TESObjectREFR *> DisplayEntry;

extern void FUN_141b10fd0(BSTArrayHeapAllocator *self);
extern void FUN_141b10d00(BSTArrayBase *self);
extern void FUN_141b10fc0(BSTArrayBase *self);
extern void FUN_141b11250(BSTArrayHeapAllocator *self);

template <class T> class BSTArray {
public:
  BSTArray() {
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&base);
  }
  ~BSTArray() {
    Clear();
    FUN_141b10fc0(&base);
    FUN_141b11250(&allocator);
  }
  void Clear() {
    T *items = static_cast<T *>(allocator.data);
    if (items) {
      unsigned count = base.size;
      for (unsigned i = 0; i < count; ++i)
        items[i].~T();
      allocator.Deallocate();
      base.size = 0;
    }
  }
  struct iterator {
    T *p;
    iterator(T *a) : p(a) {}
    T *operator->() const { return p; }
    T &operator*() const { return *p; }
    iterator &operator++() {
      ++p;
      return *this;
    }
    bool operator!=(const T *o) const { return p != o; }
  };
  iterator begin() {
    T *p = static_cast<T *>(allocator.data);
    if (!base.size)
      p = 0;
    return iterator(p);
  }
  T *end() {
    if (!base.size)
      return 0;
    return static_cast<T *>(allocator.data) + base.size;
  }
  T &operator[](unsigned i) { return static_cast<T *>(allocator.data)[i]; }
  unsigned size() const { return base.size; }
  void Remove(unsigned index) {
    if (base.size == 1) {
      T *items = static_cast<T *>(allocator.data);
      if (items) {
        unsigned count = base.size;
        for (unsigned i = 0; i < count; ++i)
          items[i].~T();
        base.size = 0;
      }
    } else {
      (*this)[index].~T();
      base.MoveItems(allocator.data, index, index + 1, base.size - index - 1,
                     sizeof(T));
      --base.size;
    }
  }

  BSTArrayHeapAllocator allocator;
  BSTArrayBase base;
};

namespace Workshop {
class WorkshopMenuNode {
public:
  char pad00[0x38];
  TESForm *pForm;
};
} // namespace Workshop
using Workshop::WorkshopMenuNode;

class WorkshopMenu;
struct BuildListLambda {
  WorkshopMenu *menu;
  bool *abLeft;
  BSTArray<LoadEntry> *tmploadTaskA;
};
struct PruneLambda {
  PruneLambda(BSTArray<LoadEntry> *a) : tmploadTaskA(a) {}
  BSTArray<LoadEntry> *tmploadTaskA;
};
extern void FUN_140bfd670(WorkshopMenuNode *self, BuildListLambda &fn,
                          unsigned short a, unsigned b, bool c);
extern void FUN_140bfbbe0(BSTArray<LoadEntry> *self, const PruneLambda &fn,
                          unsigned a);
extern unsigned FUN_140bff9f0(BSTArray<LoadEntry> *self,
                              const LoadEntry &aValue);
extern void FUN_140c00320(BSTArray<LoadEntry> *self, unsigned aiIndex,
                          unsigned aiHowMany);
extern unsigned short DAT_1458df5dc;
struct SelectedLambda;
extern bool FUN_140bf9720(const SelectedLambda *fn, DisplayEntry entry,
                          unsigned short row);
struct SelectedLambda {
  WorkshopMenu *menu;
  unsigned *uiselectedIndexOffset;
  WorkshopMenuNode **pnode;
};
extern bool FUN_1401f8c20(WorkshopMenuNode *self, unsigned aUniqueID,
                          unsigned short &aOUTRow, unsigned short &aOUTColumn);
extern bool FUN_14020d7f0(unsigned &auiTotalAvailable, unsigned auiRow,
                          unsigned auiColumn);
extern void FUN_140bf7cd0(NiAVObject *apObj, float aAlpha);
extern WorkshopMenuNode *FUN_1401f8cd0(unsigned auiRow, unsigned &auiColumn);
extern unsigned FUN_1401f65f0(const TESForm &arItem);
extern unsigned FUN_140bf7a10(const WorkshopMenuNode &arNode);

struct SameTask {
  BSTArray<LoadEntry>::iterator &it;
  bool operator()(const LoadEntry &entry) const {
    LoadTask *a = entry.first.ptr;
    LoadTask *b = it->first.ptr;
    return a->pForm == b->pForm && a->uniqueID == b->uniqueID;
  }
};
template <class Array, class Pred>
__forceinline unsigned FindIndex(Array &array, const Pred &pred) {
  unsigned found = 0xffffffff;
  unsigned count = array.size();
  for (unsigned i = 0; i < count && found == 0xffffffff; ++i) {
    if (pred(array[i]))
      found = i;
  }
  return found;
}

__forceinline unsigned FindSelectedIndex(BSTArray<DisplayEntry> &array,
                                         const SelectedLambda &pred) {
  unsigned found = 0xffffffff;
  unsigned count = array.size();
  for (unsigned i = 0; i < count && found == 0xffffffff; ++i) {
    if (FUN_140bf9720(&pred, array[i], DAT_1458df5dc))
      found = i;
  }
  return found;
}

extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContextScope {
  unsigned previous;
  MemoryContextScope(unsigned n) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = n;
  }
  ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
};

extern WorkshopMenuNode DAT_1458e0850;
extern float DAT_1437835c0;

class WorkshopMenu {
protected:
  void LoadDisplay3D(bool abLeft, bool);
  void SetItemCount(unsigned auiCount);
  void SetPositionRotationAndStoredItemCount(TESBoundObject *pboundObj,
                                             NiAVObject *pobj, unsigned uirow,
                                             unsigned uicolumn,
                                             float afItemRotation);
  void UpdateValidDirectionArrows();

public:

  void *vtbl;
  char pad08[0x18];
  Value menuObj;
  char pad40[0xc0];
  BSTArray<NiPoint3> Item3DPositions[4];
  BSTArray<DisplayEntry> DisplayItemModelsA;
  char pad178[0x178];
  BSTArray<LoadEntry> spLoadTaskA;
  char pad308[8];
  float UpDownGlassCurrent;
  char pad314[0x6c];
  WorkshopMenuGeometry *spDisplayGeometry;
  char pad388[0xa6];
  bool bInEditMode;
};

// src: PC_PDB_2019 0x140bf3410
void WorkshopMenu::LoadDisplay3D(bool abLeft, bool) {
  MemoryContextScope context(0x42);
  FUN_141b98df0(spDisplayGeometry->spRoot);
  SetItemCount(0);

  BSTArray<LoadEntry> tmploadTaskA;
  BuildListLambda lambda = {this, &abLeft, &tmploadTaskA};
  FUN_140bfd670(&DAT_1458e0850, lambda, 0, 0, true);
  FUN_140bfbbe0(&spLoadTaskA, PruneLambda(&tmploadTaskA), 0);

  {
  BSTArray<LoadEntry>::iterator it = tmploadTaskA.begin();
  LoadEntry *last = tmploadTaskA.end();
  for (; it != last; ++it) {
    SameTask same = {it};
    unsigned found = FindIndex(spLoadTaskA, same);
    if (found == 0xffffffff)
      FUN_140bff9f0(&spLoadTaskA, *it);
  }
  }
  tmploadTaskA.Clear();

  for (unsigned uiIndex = 0; uiIndex < DisplayItemModelsA.size(); ++uiIndex) {
    unsigned loadIndex = 0xffffffff;
    for (unsigned j = 0; loadIndex == 0xffffffff && j < spLoadTaskA.size();
         ++j) {
      if (spLoadTaskA[j].first->pForm->formID ==
              DisplayItemModelsA[uiIndex].first.pForm->formID &&
          spLoadTaskA[j].first->uniqueID ==
              DisplayItemModelsA[uiIndex].first.uiUniqueID) {
        loadIndex = j;
        DisplayItemModelsA[uiIndex].first.usRow =
            static_cast<unsigned short>(spLoadTaskA[j].second.x);
        DisplayItemModelsA[uiIndex].first.usColumn =
            static_cast<unsigned short>(spLoadTaskA[j].second.y);

        bool moving = fabsf(UpDownGlassCurrent) > 0.01f;
        unsigned uirow = DisplayItemModelsA[uiIndex].first.usRow;
        if ((moving && DisplayItemModelsA[uiIndex].first.usRow < 3 && uirow > 1) ||
            (!moving && DisplayItemModelsA[uiIndex].first.usRow < 2 && uirow > 0)) {
          if (!(abLeft && uirow == 1 &&
                DisplayItemModelsA[uiIndex].first.usColumn >=
                    Item3DPositions[1].size())) {
            NiAVObject *pobj = DisplayItemModelsA[uiIndex].first.sp3D;
            SetPositionRotationAndStoredItemCount(
                DisplayItemModelsA[uiIndex].first.pBoundObj, pobj, uirow,
                DisplayItemModelsA[uiIndex].first.usColumn,
                DisplayItemModelsA[uiIndex].first.fItemRotation);
            spDisplayGeometry->spRoot->AttachChild(pobj, true);
          }
        }
        if (!bInEditMode) {
          unsigned total = 0;
          unsigned short row = 0;
          unsigned short column = 0;
          float alpha;
          if (FUN_1401f8c20(&DAT_1458e0850,
                            DisplayItemModelsA[uiIndex].first.uiUniqueID, row,
                            column) &&
              FUN_14020d7f0(total, row, column) && total <= 0)
            alpha = DAT_1437835c0;
          else
            alpha = 1.0f;
          FUN_140bf7cd0(DisplayItemModelsA[uiIndex].first.sp3D, alpha);
        }
      }
    }
    if (loadIndex == 0xffffffff) {
      DisplayItemModelsA.Remove(uiIndex);
      --uiIndex;
    } else {
      FUN_140c00320(&spLoadTaskA, loadIndex, 1);
    }

    unsigned uiselectedIndexOffset = 0;
    WorkshopMenuNode *pnode =
        FUN_1401f8cd0(DAT_1458df5dc, uiselectedIndexOffset);
    SelectedLambda selected = {this, &uiselectedIndexOffset, &pnode};
    unsigned selectedIndex = FindSelectedIndex(DisplayItemModelsA, selected);
    if (selectedIndex != 0xffffffff) {
      unsigned nextOffset;
      WorkshopMenuNode *pnext = FUN_1401f8cd0(DAT_1458df5dc + 1, nextOffset);
      unsigned stored = (pnode && !pnext && pnode->pForm)
                            ? FUN_1401f65f0(*pnode->pForm)
                            : 0;
      {
        Value arg(stored);
        menuObj.Invoke("SetItemCount", 0, &arg, 1);
      }
      unsigned isNew = pnode ? FUN_140bf7a10(*pnode) : 0;
      {
        Value arg(isNew);
        menuObj.Invoke("SetItemIsNew", 0, &arg, 1);
      }
    } else {
      Value arg(0u);
      menuObj.Invoke("SetItemCount", 0, &arg, 1);
    }
  }
  UpdateValidDirectionArrows();
}
}   // namespace f4m_140bf3410
