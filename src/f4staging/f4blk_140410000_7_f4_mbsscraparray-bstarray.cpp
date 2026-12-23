// src/f4staging/f4blk_140410000_7_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140417000
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140417000 {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
class TESObject : public TESForm {};
class TESBoundObject : public TESObject {};
class ExtraDataList {
public:
  ExtraDataList() throw();
  ~ExtraDataList() throw();
  void SetLevelItemExtra(unsigned) throw();
  void SetOverrideName(const char *) throw();
  long uiRefCount;
  char extraListData[0x24];
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  static void operator delete(void *memory) throw() {
    MemoryManager::Instance().Deallocate(memory, false);
  }
};
template <class T> struct BSTSmartPointerIntrusiveRefCount {};
template <class T,
          template <class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  BSTSmartPointer() throw() : pObject(0) {}
  BSTSmartPointer(const BSTSmartPointer &rhs) throw() : pObject(rhs.pObject) {
    if (pObject)
      _InterlockedIncrement(&pObject->uiRefCount);
  }
  ~BSTSmartPointer() throw() {
    if (pObject && !_InterlockedDecrement(&pObject->uiRefCount))
      delete pObject;
  }
  BSTSmartPointer &operator=(T *rhs) throw() {
    if (pObject != rhs) {
      if (rhs)
        _InterlockedIncrement(&rhs->uiRefCount);
      if (pObject && !_InterlockedDecrement(&pObject->uiRefCount))
        delete pObject;
      pObject = rhs;
    }
    return *this;
  }
  T *pObject;
};
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  explicit BSScrapArray(unsigned count) throw() {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    InitialReserve(allocator, count, sizeof(T));
  }
  T &operator[](unsigned i) { return static_cast<T *>(QBuffer())[i]; }
  ~BSScrapArray() throw() {
    if (data) {
      T *item = static_cast<T *>(data);
      for (unsigned i = 0, count = size; i < count; ++i, ++item)
        item->~T();
      Deallocate();
      size = 0;
    }
  }
};
class ContainerItemExtra {
public:
  ~ContainerItemExtra() throw();
  bool IsDefault() const throw();
  void AddToExtraDataList(BSTSmartPointer<ExtraDataList>,
                          TESBoundObject *) const throw();
  TESForm *ownerForm;
  union {
    TESForm *ownerGlobal;
    int ownerRank;
  } conditional;
  float healthMult;
};
class BGSKeyword;
struct KeywordChance {
  BGSKeyword *keyword;
  unsigned chance;
};
struct INSTANCE_FILTER {
  unsigned levelOverride;
  unsigned char tierStartLevel, altLevelsPerTier;
  bool epic;
  BSScrapArray<KeywordChance> keywordChances;
};
struct CALCED_OBJECT {
  TESBoundObject *object;
  const char *overrideName;
  int count;
  ContainerItemExtra itemExtra;
  INSTANCE_FILTER instanceFilter;
};
enum LeveledListAllBelowForce { LEVELED_LIST_DEFAULT };
class TESLeveledList {
public:
  void CalculateCurrentFormList(unsigned short, unsigned short,
                                BSScrapArray<CALCED_OBJECT> &,
                                LeveledListAllBelowForce, bool,
                                INSTANCE_FILTER *, const char *) throw();
};
class TESLevItem : public TESBoundObject {
public:
  char objectData[0x68 - sizeof(TESBoundObject)];
  TESLeveledList leveledList;
};
class TESContainer {
public:
  int GetObjectCount(const TESObject *) const throw();
};
class BGSInventoryList {
public:
  unsigned GetCount(const TESBoundObject *) const throw();
};
extern TESContainer *FUN_140154b60(TESForm *, unsigned) throw();
class TESObjectREFR : public TESForm {
public:
  char refData[0xe0 - sizeof(TESForm)];
  TESBoundObject *pObjectReference;
  char refData2[0x10];
  BGSInventoryList *pInventoryList;
  int GetInventoryObjectCount(TESBoundObject *object) const {
    int count = 0;
    if (object) {
      if (pInventoryList) {
        count = pInventoryList->GetCount(object);
      } else if (pObjectReference) {
        TESContainer *container = FUN_140154b60(pObjectReference, 0x544e4343);
        if (container)
          count = container->GetObjectCount(object);
      }
    }
    return count;
  }
  void AddInventoryItem(TESBoundObject *, BSTSmartPointer<ExtraDataList>,
                        unsigned, TESObjectREFR *, const INSTANCE_FILTER *,
                        const TESObjectREFR *) throw();
};
struct lambda_f5aeb87ce47e6d80026f2fe45e791488 {
  unsigned short &usLevel;
  TESObjectREFR *pThis;
  void operator()(TESLevItem *apLev) const;
};
// src: PC_PDB_2019 0x140417000
void lambda_f5aeb87ce47e6d80026f2fe45e791488::operator()(
    TESLevItem *apLev) const {
  if (apLev) {
    BSScrapArray<CALCED_OBJECT> calcobjA(16);
    apLev->leveledList.CalculateCurrentFormList(
        usLevel, 1, calcobjA, LEVELED_LIST_DEFAULT, true, 0, 0);
    for (unsigned i = 0; i < calcobjA.size; ++i) {
      int have = pThis->GetInventoryObjectCount(calcobjA[i].object);
      if (have < calcobjA[i].count) {
        BSTSmartPointer<ExtraDataList> spExtra;
        spExtra = new ExtraDataList;
        spExtra.pObject->SetLevelItemExtra(apLev->iFormID);
        if (!calcobjA[i].itemExtra.IsDefault())
          calcobjA[i].itemExtra.AddToExtraDataList(spExtra,
                                                   calcobjA[i].object);
        const char *name = calcobjA[i].overrideName;
        if (name && *name)
          spExtra.pObject->SetOverrideName(name);
        pThis->AddInventoryItem(calcobjA[i].object, spExtra,
                                      calcobjA[i].count - have, 0,
                                      &calcobjA[i].instanceFilter, 0);
      }
    }
  }
}
}   // namespace f4m_140417000
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
