// src/f4staging/f4blk_140c10000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140c10370
namespace f4m_140c10370 {
namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, unsigned int auiData,
                 unsigned int aInitialValue) throw();
void GenerateCRC(unsigned int &aiCRC, unsigned __int64 auiData,
                 unsigned int aInitialValue) throw();
}

class BSFixedString {
public:
  const char *data;
};

__forceinline void HashKey(unsigned &hash, int key) {
  BSCRC32::GenerateCRC(hash, (unsigned)key, 0);
}
__forceinline void HashKey(unsigned &hash, const BSFixedString &key) {
  BSCRC32::GenerateCRC(hash, (unsigned __int64)key.data, 0);
}
__forceinline bool KeyEquals(int a, int b) { return a == b; }
__forceinline bool KeyEquals(const BSFixedString &a, const BSFixedString &b) {
  return a.data == b.data;
}

template <class Key, class Value> struct ScatterTable {
  struct Entry {
    Key key;
    Value value;
    Entry *next;
  };
  void *tableState;
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  __forceinline Entry *Find(const Key &key) const {
    unsigned hash;
    HashKey(hash, key);
    Entry *match = 0;
    if (entries) {
      Entry *e = entries + ((capacity - 1) & hash);
      if (e && e->next) {
        do {
          if (KeyEquals(e->key, key)) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  __forceinline bool GetAt(const Key &key, Value &output) const {
    Entry *e = Find(key);
    bool hit = e != 0;
    if (hit)
      output = e->value;
    return hit;
  }
};

struct PipboyValue {
  void *methods;
  char valueState[16];
};
struct PipboyUInt : PipboyValue {
  unsigned value;
};
struct PipboyArray : PipboyValue {
  PipboyValue **data;
};
struct PipboyObject : PipboyValue {
  ScatterTable<BSFixedString, PipboyValue *> MemberMap;
  template <class T> __forceinline T *Get(const BSFixedString &key) const {
    PipboyValue *value = 0;
    MemberMap.GetAt(key, value);
    return static_cast<T *>(value);
  }
};
extern BSFixedString DAT_145a69380;

class TESForm {
public:
  char formHeader[0x14];
  unsigned formID;
};

class BGSInventoryItem {
public:
  class Stack;
  TESForm *object;
  const Stack *GetStackAt(unsigned auiIndex) const throw();
};

class PipboyInventoryData {
public:
  struct StackEntry {
    PipboyObject *object;
  };
  struct StackList {
    struct Node {
      Node *next;
      Node *prev;
      StackEntry *value;
    };
    struct iterator {
      Node *node;
      bool operator!=(const iterator &arRhs) const {
        return node != arRhs.node;
      }
      void operator++() { node = node->next; }
      StackEntry *operator*() const { return node->value; }
    };
    Node *head;
    iterator begin() const {
      iterator it = {head ? head->next : 0};
      return it;
    }
    iterator end() const {
      iterator it = {head};
      return it;
    }
  };
  struct ItemEntry {
    StackList Stacks;
  };

private:
  StackEntry *GetMergeableStackEntry(const BGSInventoryItem *apInventoryItem,
                                     const BGSInventoryItem::Stack *apStack);
  bool IsUIMergeableStack(const BGSInventoryItem::Stack *apStack1,
                          const BGSInventoryItem::Stack *apStack2) const
      throw();
  char dataGroupAndSinks[0xe8];
  PipboyObject &rInventoryObject;
  ScatterTable<int, ItemEntry *> ItemEntries;
};

// src: PC_PDB_2019 0x140c10370
PipboyInventoryData::StackEntry *PipboyInventoryData::GetMergeableStackEntry(
    const BGSInventoryItem *apInventoryItem,
    const BGSInventoryItem::Stack *apStack) {
  ItemEntry *pItemEntry;
  if (ItemEntries.GetAt(apInventoryItem->object->formID, pItemEntry)) {
    for (StackList::iterator it = pItemEntry->Stacks.begin();
         it != pItemEntry->Stacks.end(); ++it) {
      StackEntry *pStackEntry = *it;
      PipboyArray *pStackIDs =
          pStackEntry->object->Get<PipboyArray>(DAT_145a69380);
      unsigned uiStackID =
          static_cast<PipboyUInt *>(pStackIDs->data[0])->value;
      if (IsUIMergeableStack(apInventoryItem->GetStackAt(uiStackID), apStack))
        return pStackEntry;
    }
  }
  return 0;
}
}   // namespace f4m_140c10370

// @f4 0x140c10500
namespace f4m_140c10500 {
extern "C" int FUN_140c1ab10(void* self);
extern "C" bool FUN_1400828d0(void* a, void* b);

struct Cls_140c10500 {
    uint8_t unk00[0x18];
    void* unk18;
};

extern "C" bool FUN_140c10500(Cls_140c10500* self, Cls_140c10500* a, Cls_140c10500* b)
{
    if (a == nullptr || b == nullptr) {
        return false;
    }
    void* pa = a->unk18;
    int ebp;
    if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(pa) + 8) == nullptr) {
        ebp = 0;
    } else {
        ebp = FUN_140c1ab10(pa);
    }
    void* pb = b->unk18;
    int ebx;
    if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(pb) + 8) == nullptr) {
        ebx = 0;
    } else {
        ebx = FUN_140c1ab10(pb);
    }
    if (ebp != 0 || ebx != 0) {
        if (FUN_1400828d0(a->unk18, b->unk18)) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_140c10500

// @f4 0x140c10b60
namespace f4m_140c10b60 {
struct PipboyValue;
struct ValueMethods {
  void (*base[5])();
  void (*Changed)(PipboyValue *) throw();
};
struct PipboyValue {
  ValueMethods *methods;
  char valueState[16];
};
struct PipboyUInt : PipboyValue {
  unsigned value;
  void Set(unsigned next) throw() {
    if (value != next) {
      value = next;
      methods->Changed(this);
    }
  }
};
class BSFixedStringCS {
public:
  const char *data;
  BSFixedStringCS(const BSFixedStringCS &) throw();
  BSFixedStringCS(const char *) throw();
  BSFixedStringCS& operator=(const BSFixedStringCS&) throw();
  ~BSFixedStringCS() throw();
};
struct PipboyString : PipboyValue {
  BSFixedStringCS value;
  void Set(BSFixedStringCS replacement) throw() {
    if (value.data != replacement.data) {
      value = replacement;
      methods->Changed(this);
    }
  }
};
extern void FUN_141b10830(unsigned &aiCRC, unsigned __int64 auiData,
                          unsigned aInitialValue) throw();
class BSFixedString {
public:
  BSFixedString(const char*) throw();
  ~BSFixedString() throw();
  const char *data;
};
struct MemberMapStorage {
  struct Entry {
    BSFixedString key;
    PipboyValue *value;
    Entry *next;
  };
  void *tableState;
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  __forceinline Entry *Find(const BSFixedString &key) const {
    unsigned hash;
    FUN_141b10830(hash, (unsigned __int64)key.data, 0);
    Entry *match = 0;
    if (entries) {
      Entry *e = entries + ((capacity - 1) & hash);
      if (e && e->next) {
        do {
          if (e->key.data == key.data) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  __forceinline bool GetAt(const BSFixedString &key,
                           PipboyValue *&output) const {
    Entry *e = Find(key);
    bool hit = e != 0;
    if (hit)
      output = e->value;
    return hit;
  }
};
struct PipboyObject : PipboyValue {
  MemberMapStorage MemberMap;
  template <class T> __forceinline T *Get(const BSFixedString &key) const {
    PipboyValue *value = 0;
    MemberMap.GetAt(key, value);
    return static_cast<T *>(value);
  }
};
struct PipboyArray : PipboyValue {
  PipboyValue **data;
  PipboyObject* GetObject(unsigned index) const { return static_cast<PipboyObject*>(data[index]); }
};
struct TESBoundObject {
  char formHeader[0x1a];
  unsigned char formType;
};
struct BGSLocalizedString { const char* data; };
struct TESAmmo : TESBoundObject {
  char formData[0x178 - sizeof(TESBoundObject)];
  BGSLocalizedString shortDesc;
};
struct PlayerCharacter {
  char playerData[0xd80];
  void* weaponAmmoRef;
};
extern PlayerCharacter* DAT_145aa4388;
class BGSInventoryItem {
public:
  struct Stack {
    char referenceData[0x10];
    Stack* nextStack;
    void* extra;
    unsigned count;
    unsigned short flags;
    bool IsTemporary() const { return (flags >> 5) & 1; }
  };
  TESBoundObject* object;
  Stack* stackData;
  template<class Visitor> __forceinline void VisitStacks(Visitor& visit) const {
    const Stack* stack = stackData;
    bool more;
    do {
      if (!stack) break;
      more = visit(stack);
      stack = stack->nextStack;
    } while (more);
  }
};
class PipboyInventoryData {
  char dataGroupAndSinks[0xe8];
  PipboyObject& rInventoryObject;
  void RepopulateItem(const BGSInventoryItem* apInventoryItem);
  void IncrementVersion() throw();
};
struct StackEntry { PipboyObject* object; };
extern void FUN_140c11300(PipboyInventoryData*, const BGSInventoryItem*) throw();
extern bool FUN_140aed530(const BGSInventoryItem&, unsigned) throw();
extern void FUN_140c0d7b0(PipboyInventoryData*, const BGSInventoryItem*, const BGSInventoryItem::Stack*, unsigned) throw();
extern StackEntry* FUN_140c10370(PipboyInventoryData*, const BGSInventoryItem*, const BGSInventoryItem::Stack*) throw();
extern void FUN_140c0fcb0(PipboyInventoryData*, int, PipboyObject*) throw();
extern int FUN_1400431d0(char*, unsigned __int64, const char*, ...) throw();
extern unsigned FUN_140c04260(const PipboyArray*) throw();
extern const char* FUN_1401b2e10(const BGSLocalizedString*) throw();
extern bool FUN_141b42a40(const char*, const BSFixedStringCS&) throw();
extern bool FUN_14030d220(const TESAmmo*) throw();
extern PipboyString* FUN_140c17150(PipboyObject*, const BSFixedString&) throw();
extern BSFixedString DAT_145a69388, DAT_145a69338, DAT_145a693a8;

struct AddInventoryStack {
  PipboyInventoryData* self;
  const BGSInventoryItem* apInventoryItem;
  unsigned stackID, count;
  __forceinline bool operator()(const BGSInventoryItem::Stack* stack) {
    count += stack->count;
    if (!stack->IsTemporary() && FUN_140aed530(*apInventoryItem, stackID) && stack->count > 0)
      FUN_140c0d7b0(self, apInventoryItem, stack, stackID);
    ++stackID;
    return true;
  }
};
struct RefreshComparison {
  PipboyInventoryData* self;
  const BGSInventoryItem* apInventoryItem;
  __forceinline bool operator()(const BGSInventoryItem::Stack* stack) const {
    StackEntry* entry = FUN_140c10370(self, apInventoryItem, stack);
    if (entry)
      FUN_140c0fcb0(self, apInventoryItem->object->formType, entry->object);
    return true;
  }
};

// src: PC_PDB_2019 0x140c10b60
void PipboyInventoryData::RepopulateItem(const BGSInventoryItem* apInventoryItem) {
  FUN_140c11300(this, apInventoryItem);
  AddInventoryStack add = {this, apInventoryItem, 0, 0};
  apInventoryItem->VisitStacks(add);
  RefreshComparison update = {this, apInventoryItem};
  apInventoryItem->VisitStacks(update);
  if (apInventoryItem->object->formType == 44) {
    char arrayKeyChar[10];
    FUN_1400431d0(arrayKeyChar, sizeof(arrayKeyChar), "%d", 43);
    BSFixedString arrayKey(arrayKeyChar);
    PipboyArray* items = rInventoryObject.Get<PipboyArray>(arrayKey);
    const TESAmmo* ammo = static_cast<const TESAmmo*>(apInventoryItem->object);
    if (items) {
      for (unsigned i = 0; i < FUN_140c04260(items); ++i) {
        PipboyObject* item = static_cast<PipboyObject*>(items->data[i]);
        PipboyArray* stats = item->Get<PipboyArray>(DAT_145a69388);
        for (unsigned j = 0; j < FUN_140c04260(stats); ++j) {
          PipboyObject* stat = stats->GetObject(j);
          PipboyString* name = stat->Get<PipboyString>(DAT_145a69338);
          if (!name) continue;
          bool same;
          {
            BSFixedStringCS text(name->value);
            same = FUN_141b42a40(FUN_1401b2e10(&ammo->shortDesc), text);
          }
          if (!same) continue;
          if (FUN_14030d220(ammo) && DAT_145aa4388->weaponAmmoRef) {
            PipboyString* amount = FUN_140c17150(stats->GetObject(j), DAT_145a693a8);
            if (amount) amount->Set("-");
          } else {
            PipboyUInt* amount = stats->GetObject(j)->Get<PipboyUInt>(DAT_145a693a8);
            if (amount) amount->Set(add.count);
          }
        }
      }
    }
  }
  IncrementVersion();
}
}   // namespace f4m_140c10b60

// @f4 0x140c10fa0
namespace f4m_140c10fa0 {
enum ENUM_FORM_ID : int;

struct QueuedRepopulateCategorySet {
    uint8_t data[0x20];
    void* sentinel;
    uint8_t tail[0x10];
};

class PipboyDataGroup {
public:
    uint8_t pad00[0x170];
    QueuedRepopulateCategorySet queuedRepopulateCategories;
};

struct NoOpPreviousValueFunctor {
};

class PipboyInventoryData : public PipboyDataGroup {
public:
    void QueueItemCardRepopulate(ENUM_FORM_ID aFormType);
};

extern "C" void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);
extern "C" int FUN_140c17a70(QueuedRepopulateCategorySet* set, void* sentinel, unsigned int hash,
                             const ENUM_FORM_ID* key, const ENUM_FORM_ID* value, void* previous);
extern "C" void FUN_140c1bba0(QueuedRepopulateCategorySet* set);

// src: PC_PDB_2019 0x140c10fa0
void PipboyInventoryData::QueueItemCardRepopulate(ENUM_FORM_ID aFormType)
{
    QueuedRepopulateCategorySet* set = &queuedRepopulateCategories;
    NoOpPreviousValueFunctor functor;
    unsigned int hashed;
    FUN_141b107a0(&hashed, static_cast<unsigned int>(aFormType), 0);
    unsigned int hash = hashed;
    while (!FUN_140c17a70(set, set->sentinel, hash, &aFormType, &aFormType, &functor)) {
        FUN_140c1bba0(set);
    }
}
}   // namespace f4m_140c10fa0
