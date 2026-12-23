// src/f4staging/f4blk_140af0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>

// @f4 0x140afd800
namespace f4m_140afd800 {
class TESForm {
public:
  uint8_t pad[8];
};
class TESObject : public TESForm {};
class TESBoundObject : public TESObject {};
class TESNPC : public TESForm {};

template <int A, int B> class BSUntypedPointerHandle {
public:
  unsigned handle;
};
template <class T, class U> class BSPointerHandle {
public:
  unsigned handle;
  BSPointerHandle() : handle(0) {}
  BSPointerHandle(const BSPointerHandle &o) : handle(o.handle) {}
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
    ObjectRefHandle;

struct RemoveItemData;
class TESObjectREFR {
public:
  virtual void vf0();
  virtual void vf1();
  virtual void vf2();
  virtual void vf3();
  virtual void vf4();
  virtual void vf5();
  virtual void vf6();
  virtual void vf7();
  virtual void vf8();
  virtual void vf9();
  virtual void vf10();
  virtual void vf11();
  virtual void vf12();
  virtual void vf13();
  virtual void vf14();
  virtual void vf15();
  virtual void vf16();
  virtual void vf17();
  virtual void vf18();
  virtual void vf19();
  virtual void vf20();
  virtual void vf21();
  virtual void vf22();
  virtual void vf23();
  virtual void vf24();
  virtual void vf25();
  virtual void vf26();
  virtual void vf27();
  virtual void vf28();
  virtual void vf29();
  virtual void vf30();
  virtual void vf31();
  virtual void vf32();
  virtual void vf33();
  virtual void vf34();
  virtual void vf35();
  virtual void vf36();
  virtual void vf37();
  virtual void vf38();
  virtual void vf39();
  virtual void vf40();
  virtual void vf41();
  virtual void vf42();
  virtual void vf43();
  virtual void vf44();
  virtual void vf45();
  virtual void vf46();
  virtual void vf47();
  virtual void vf48();
  virtual void vf49();
  virtual void vf50();
  virtual void vf51();
  virtual void vf52();
  virtual void vf53();
  virtual void vf54();
  virtual void vf55();
  virtual void vf56();
  virtual void vf57();
  virtual void vf58();
  virtual void vf59();
  virtual void vf60();
  virtual void vf61();
  virtual void vf62();
  virtual void vf63();
  virtual void vf64();
  virtual void vf65();
  virtual void vf66();
  virtual void vf67();
  virtual void vf68();
  virtual void vf69();
  virtual void vf70();
  virtual void vf71();
  virtual void vf72();
  virtual void vf73();
  virtual void vf74();
  virtual void vf75();
  virtual void vf76();
  virtual void vf77();
  virtual void vf78();
  virtual void vf79();
  virtual void vf80();
  virtual void vf81();
  virtual void vf82();
  virtual void vf83();
  virtual void vf84();
  virtual void vf85();
  virtual void vf86();
  virtual void vf87();
  virtual void vf88();
  virtual void vf89();
  virtual void vf90();
  virtual void vf91();
  virtual void vf92();
  virtual void vf93();
  virtual void vf94();
  virtual void vf95();
  virtual void vf96();
  virtual void vf97();
  virtual void vf98();
  virtual void vf99();
  virtual void vf100();
  virtual void vf101();
  virtual void vf102();
  virtual void vf103();
  virtual void vf104();
  virtual void vf105();
  virtual void vf106();
  virtual void vf107();
  virtual void vf108();
  virtual ObjectRefHandle RemoveItem(RemoveItemData &arData);
};
enum AQUIRE_TYPE { kBarterAdd = 5 };
class PlayerCharacter : public TESObjectREFR {
public:
  void AddPlayerAddItemEvent(TESObject *apObject, TESForm *apOwner,
                             TESObjectREFR *apContainer, AQUIRE_TYPE aeType);
};
class Actor {
public:
  TESNPC *GetNPC() const;
};

class BGSInventoryItem {
public:
  TESBoundObject *object;
};
class BGSInventoryInterface {
public:
  const BGSInventoryItem *RequestInventoryItem(const unsigned &arHandleID) const;
};

extern BGSInventoryInterface *DAT_1458d4980;
extern PlayerCharacter *DAT_145aa4388;
extern char DAT_1436cdad4;

extern void FUN_141b107a0(unsigned &aiCRC, unsigned auiData, unsigned aInitialValue);
extern void FUN_141b10d00(void *self);
extern void FUN_141b10fc0(void *self);
extern void FUN_141b11be0(void *self);
extern void FUN_140034fd0(void *self);

struct StackEntry {
  unsigned key;
  unsigned value;
  StackEntry *next;
};
struct NoOpPreviousValueFunctor {};
extern bool FUN_1400345a0(void *self, void *apTable, unsigned auiHashValue,
                          unsigned const &aKey, unsigned const &aValue,
                          NoOpPreviousValueFunctor &arPreviousValueHandler);
extern void FUN_1400363d0(void *self);

struct StackTable {
  uint64_t head;
  unsigned flags;
  unsigned capacity;
  unsigned freeCount;
  unsigned freeIdx;
  void *sentinel;
  void *alloc;
  StackEntry *entries;
  StackTable()
      : capacity(0), freeCount(0), freeIdx(0), sentinel(&DAT_1436cdad4),
        entries(0) {}
  ~StackTable() { FUN_140034fd0(&flags); }
  __forceinline void Set(unsigned key) {
    unsigned h;
    FUN_141b107a0(h, key, 0);
    unsigned hashValue = h;
    NoOpPreviousValueFunctor functor;
    while (!FUN_1400345a0(&flags, entries, hashValue, key, key, functor))
      FUN_1400363d0(&flags);
  }
};

struct Iterator {
  enum Position { First, End };
  Iterator(const StackEntry *entries, unsigned capacity, Position position);
  StackEntry *entry;
  StackEntry *limit;
  bool atOccupiedOrEnd() const { return entry >= limit || entry->next != 0; }
  void skip() {
    while (!atOccupiedOrEnd()) {
      ++entry;
    }
  }
  Iterator &operator++() {
    do {
      ++entry;
    } while (entry < limit && !entry->next);
    return *this;
  }
  StackEntry *operator->() const { return entry; }
  bool operator!=(const Iterator &other) const { return entry != other.entry; }
};
struct SourceTable {
  unsigned flags;
  unsigned capacity;
  unsigned freeCount;
  unsigned freeIdx;
  void *sentinel;
  void *alloc;
  StackEntry *entries;
};
inline Iterator::Iterator(const StackEntry *e, unsigned cap, Position position)
    : entry(0), limit(0) {
  StackEntry *table = const_cast<StackEntry *>(e);
  if (position == First) {
    if (table) {
      limit = table + cap;
      entry = table;
      skip();
    }
  } else {
    entry = table ? table + cap : 0;
    limit = entry;
  }
}

class BarterMenu {
public:
  class ItemBarterData {
  public:
    int GetBarterQuantity() const;
    uint8_t pad[8];
    SourceTable stacks;
  };
};

extern void FUN_141b11be0(void *self);
struct SmallArray {
  unsigned capacity : 31;
  unsigned local : 1;
  void *data;
  uint64_t inlineStorage;
  unsigned size;
  SmallArray() {
    capacity = 0;
    local = 1;
    FUN_141b10d00(&size);
  }
  ~SmallArray() {
    if (local || data) {
      FUN_141b11be0(this);
      size = 0;
    }
    FUN_141b10fc0(&size);
  }
};
struct RemoveItemData {
  SmallArray stackData;
  TESBoundObject *object;
  int count;
  int reason;
  TESObjectREFR *otherContainer;
  void *dropLoc;
  void *rotate;
  RemoveItemData(TESBoundObject *apObject, int aiCount, int aeReason,
                 TESObjectREFR *apOther)
      : object(apObject), count(aiCount), reason(aeReason),
        otherContainer(apOther), dropLoc(0), rotate(0) {}
};

struct DataLambda {
  RemoveItemData *data;
  DataLambda(RemoveItemData *d) : data(d) {}
};
extern void FUN_140b00c30(SourceTable *self, const DataLambda &apFunctor);

struct InnerLambda {
  const BGSInventoryItem **pitem;
  TESObjectREFR **ref1;
  TESBoundObject **pobj;
  TESObjectREFR **ref2;
  StackTable *stackToStackMap;
  unsigned *maxSourceStack;
  int *amountRemainingToTrade;
};
extern int FUN_140afdcf0(InnerLambda *self, unsigned aStack, unsigned aValue);

struct lambda_87787bd6d25ba9a81b81318957021469 {
  Actor *&actor;
  TESObjectREFR *&ref1;
  TESObjectREFR *&ref2;
  int operator()(const unsigned &arhItem,
                 BarterMenu::ItemBarterData *apData) const;
};

static __forceinline TESBoundObject *ObjectOf(const BGSInventoryItem *p) {
  if (p)
    return p->object;
  return 0;
}
// src: PC_PDB_2019 0x140afd800
int lambda_87787bd6d25ba9a81b81318957021469::operator()(
    const unsigned &arhItem, BarterMenu::ItemBarterData *apData) const {
  const unsigned &id = arhItem;
  const BGSInventoryItem *pitem = DAT_1458d4980->RequestInventoryItem(id);
  TESBoundObject *pobj = ObjectOf(pitem);
  if (pobj) {
    TESObjectREFR *container = ref1;
    Actor *a = actor;
    PlayerCharacter *player = DAT_145aa4388;
    player->AddPlayerAddItemEvent(pobj, a->GetNPC(), container, kBarterAdd);
  }

  int quantity = apData->GetBarterQuantity();
  int amountRemainingToTrade = abs(quantity);
  if (quantity > 0) {
    StackTable stackToStackMap;
    unsigned maxSourceStack = 0;
    Iterator it(apData->stacks.entries, apData->stacks.capacity, Iterator::First);
    Iterator last(apData->stacks.entries, apData->stacks.capacity, Iterator::End);
    while (it != last) {
      unsigned key = it->key;
      stackToStackMap.Set(key);
      if (key > maxSourceStack)
        maxSourceStack = key;
      ++it;
    }
    InnerLambda inner = {&pitem, &ref1, &pobj, &ref2, &stackToStackMap,
                         &maxSourceStack, &amountRemainingToTrade};
    Iterator it2(apData->stacks.entries, apData->stacks.capacity, Iterator::First);
    Iterator last2(apData->stacks.entries, apData->stacks.capacity, Iterator::End);
    int action = 1;
    while (it2 != last2 && action == 1) {
      action = FUN_140afdcf0(&inner, it2->key, it2->value);
      ++it2;
    }
  } else if (quantity < 0) {
    if (pitem) {
      RemoveItemData data(pitem->object, amountRemainingToTrade, 2, ref2);
      FUN_140b00c30(&apData->stacks, DataLambda(&data));
      DAT_145aa4388->RemoveItem(data);
    }
  }
  return 1;
}
}   // namespace f4m_140afd800
