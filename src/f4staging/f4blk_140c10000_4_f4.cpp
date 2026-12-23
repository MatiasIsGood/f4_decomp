// src/f4staging/f4blk_140c10000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140c142f0
namespace f4m_140c142f0 {
struct PipboyValue;
struct ValueMethods {
  void (*base[5])();
  void (*Changed)(PipboyValue *);
};
struct PipboyValue {
  ValueMethods *methods;
  char valueState[16];
};
struct PipboyBool : PipboyValue {
  bool value;
  void Set(bool flag) {
    if (value != flag) {
      value = flag;
      methods->Changed(this);
    }
  }
};
struct PipboyUInt : PipboyValue {
  unsigned value;
};
struct BSFixedStringCS {
  const char *data;
  void FUN_141b42770(const BSFixedStringCS &);
  BSFixedStringCS *FUN_141b42740(const char *);
  void FUN_141b427e0();
  ~BSFixedStringCS() { FUN_141b427e0(); }
};
struct PipboyString : PipboyValue {
  BSFixedStringCS value;
};
void FUN_141b10830(unsigned &, const char *, unsigned);
struct BSFixedString {
  const char *data;
  bool operator==(const BSFixedString &rhs) const { return data == rhs.data; }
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
  Entry *Find(const BSFixedString &key) const {
    unsigned hash;
    FUN_141b10830(hash, key.data, 0);
    Entry *match = 0;
    Entry *e = 0;
    if (entries) {
      e = entries + ((capacity - 1) & hash);
      if (e && e->next) {
        do {
          if (e->key == key) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  bool GetAt(const BSFixedString &key, PipboyValue *&output) const {
    Entry *e = Find(key);
    bool hit = e != 0;
    if (hit)
      output = e->value;
    return hit;
  }
};
struct PipboyObject : PipboyValue {
  MemberMapStorage MemberMap;
  template <class T> T *Get(const BSFixedString &key) const {
    PipboyValue *value = 0;
    MemberMap.GetAt(key, value);
    return static_cast<T *>(value);
  }
};
template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
};
struct PipboyArray : PipboyValue {
  BSTArray<PipboyValue *> Elements;
};
unsigned FUN_140c04260(const PipboyArray *);
extern BSFixedString DAT_145a693d0;
extern BSFixedString DAT_145a69338;
extern BSFixedString DAT_145a69360;
extern BSFixedString DAT_145a69378;
class TESForm;
struct BGSInventoryItem {
  TESForm *object;
};
class BGSInventoryInterface {
public:
  BGSInventoryItem *FUN_1401a3650(const unsigned &);
};
class FavoritesManager {
public:
  bool FUN_1412707b0(TESForm *);
};
extern BGSInventoryInterface *DAT_1458d4980;
extern FavoritesManager *DAT_145a5fc90;
struct NameSource;
struct NameMethods {
  void (*base[8])();
  const char *(*GetName)(NameSource *);
};
struct NameSource {
  NameMethods *methods;
};
struct Component {
  char formState[0x68];
  NameSource fullName;
};
struct ComponentEvent {
  Component *component;
  bool favorite;
};
struct lambda_c2c85e48c587e3423afd91b2ce165a49 {
  ComponentEvent *event;
  void operator()(PipboyArray *apArray) const;
};
// src: PC_PDB_2019 0x140c142f0
void lambda_c2c85e48c587e3423afd91b2ce165a49::operator()(
    PipboyArray *apArray) const {
  if (!apArray)
    return;
  for (unsigned i = 0; i < FUN_140c04260(apArray); ++i) {
    PipboyObject *item = static_cast<PipboyObject *>(apArray->Elements[i]);
    if (!item)
      continue;
    PipboyArray *components = item->Get<PipboyArray>(DAT_145a693d0);
    if (components) {
      for (unsigned j = 0; j < FUN_140c04260(components); ++j) {
        PipboyObject *component =
            static_cast<PipboyObject *>(components->Elements[j]);
        bool same;
        {
          BSFixedStringCS name;
          name.FUN_141b42770(
              component->Get<PipboyString>(DAT_145a69338)->value);
          BSFixedStringCS label;
          NameSource &source = event->component->fullName;
          same = name.data ==
                 label.FUN_141b42740(source.methods->GetName(&source))->data;
        }
        if (same)
          component->Get<PipboyBool>(DAT_145a69360)->Set(event->favorite);
      }
    }
    unsigned handle = item->Get<PipboyUInt>(DAT_145a69378)->value;
    BGSInventoryItem *inventoryItem = DAT_1458d4980->FUN_1401a3650(handle);
    if (inventoryItem) {
      TESForm *form = inventoryItem->object;
      FavoritesManager *manager = DAT_145a5fc90;
      PipboyBool *value = item->Get<PipboyBool>(DAT_145a69360);
      value->Set(manager->FUN_1412707b0(form));
    }
  }
}
}   // namespace f4m_140c142f0
