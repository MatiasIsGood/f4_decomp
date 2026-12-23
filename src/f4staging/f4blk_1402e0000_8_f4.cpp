// src/f4staging/f4blk_1402e0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1402e8810
namespace f4m_1402e8810 {
class BSReadWriteLock;
class TESBoundObject;
class BGSInventoryList;

extern void FUN_141b10930(BSReadWriteLock *self);
extern void FUN_141b10bf0(BSReadWriteLock *self);
extern int FUN_1402e9d10(void *self, const struct BGSInventoryItem &arItem);
extern unsigned int FUN_1401abb40(BGSInventoryList const *self, TESBoundObject const *apObject);
extern unsigned int FUN_1401abbb0(BGSInventoryList const *self, TESBoundObject const *apObject);
extern unsigned int FUN_14021e9c0(void *self, TESBoundObject *aP0, unsigned int aP1);

struct BGSInventoryItem {
  void *object;
  void *stack;
};

class TESForm {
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
  virtual void Unk_0A();
  virtual void Unk_0B();
  virtual void Unk_0C();
  virtual void Unk_0D();
  virtual void Unk_0E();
  virtual void Unk_0F();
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
  virtual void Unk_1A();
  virtual void Unk_1B();
  virtual void Unk_1C();
  virtual void Unk_1D();
  virtual void Unk_1E();
  virtual void Unk_1F();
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
  virtual void Unk_2A();
  virtual void Unk_2B();
  virtual void Unk_2C();
  virtual void Unk_2D();
  virtual bool IsBoundObject() const;
  uint8_t unk08[0x12];
  uint8_t formType;
};

struct BSReadLockedList {
  uint8_t unk00[0x58];
  BGSInventoryItem *data;
  uint32_t capacity;
  uint32_t unk64;
  uint32_t size;
  uint8_t unk6C[12];
  uint8_t lock[8];
  bool empty() const { return size == 0; }
  BGSInventoryItem *begin() const { return empty() ? 0 : data; }
  BGSInventoryItem *end() const { return empty() ? 0 : data + size; }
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

struct ItemTuple {
  TESBoundObject *first;
  uint32_t second;
  ItemTuple(TESBoundObject *f, uint32_t s) : first(f), second(s) {}
  ItemTuple &operator=(const ItemTuple &o) {
    if (&o != this) {
      first = o.first;
      second = o.second;
    }
    return *this;
  }
};

struct ItemTupleArray {
  void *allocator;
  ItemTuple *data;
  uint32_t capacity;
  uint32_t pad;
  uint32_t size;
};

struct ComponentFinder {
  TESForm *form;
  ItemTupleArray *outItems;
  void *requiredItems;
  uint32_t count;
  uint32_t needed;
  bool firstPass;
};

static __forceinline void Scan(BGSInventoryList &list, ComponentFinder &invfunc, uint32_t &needed) {
  BSReadLockedList *l = reinterpret_cast<BSReadLockedList *>(&list);
  ReadLock lock(reinterpret_cast<BSReadWriteLock *>(l->lock));
  ItemIter it(l->begin());
  BGSInventoryItem *end = l->end();
  if (it != end) {
    for (; it != end; ++it) {
      if (FUN_1402e9d10(&invfunc, *it) != 1)
        break;
    }
    needed = invfunc.needed;
  }
}

// src: PC_PDB_2019 0x1402e8810
bool ListHasItem(BGSInventoryList &arList, TESForm *apForm, uint32_t auiCount,
                 ItemTupleArray *apOutItemA, uint32_t *apiOutNeedsMore,
                 void *apRequiredItemsA) {
  bool result = false;
  if (apForm->formType == 8) {
    ComponentFinder invfunc;
    invfunc.form = apForm;
    invfunc.outItems = apOutItemA;
    invfunc.requiredItems = apRequiredItemsA;
    invfunc.count = auiCount;
    invfunc.needed = auiCount;
    invfunc.firstPass = true;
    uint32_t needed = auiCount;
    Scan(arList, invfunc, needed);
    invfunc.firstPass = false;
    Scan(arList, invfunc, needed);
    result = needed == 0;
    if (!result && apiOutNeedsMore)
      *apiOutNeedsMore = needed;
  } else if (apForm->IsBoundObject()) {
    TESBoundObject *obj = reinterpret_cast<TESBoundObject *>(apForm);
    uint32_t have = FUN_1401abb40(&arList, obj) - FUN_1401abbb0(&arList, obj);
    if (have >= auiCount) {
      result = true;
      if (apOutItemA) {
        uint32_t idx = 0xFFFFFFFFu;
        uint32_t n = apOutItemA->size;
        for (uint32_t i = 0; i < n; ++i) {
          if (idx != 0xFFFFFFFFu)
            break;
          if (obj == apOutItemA->data[i].first)
            idx = i;
        }
        if (idx != 0xFFFFFFFFu) {
          ItemTuple &e = apOutItemA->data[idx];
          ItemTuple updated(apOutItemA->data[idx].first, auiCount);
          if (e.second < auiCount)
            e = updated;
        } else {
          FUN_14021e9c0(apOutItemA, obj, auiCount);
        }
      }
    } else if (apiOutNeedsMore) {
      *apiOutNeedsMore = auiCount - have;
    }
  }
  return result;
}
}   // namespace f4m_1402e8810
