// src/f4staging/f4blk_140c10000_0_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "ENUM_FORM_ID.h"
#include "MemoryManager.h"
#include <string.h>

// @f4 0x140c105b0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_140c105b0 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
struct PipboyValue {
  void *methods;
  char valueState[16];
};
struct PipboyUInt : PipboyValue {
  unsigned value;
};
extern void FUN_141b10830(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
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
    FUN_141b10830(hash, (unsigned __int64)key.pData, 0);
    Entry *match = 0;
    if (entries) {
      Entry *e = entries + ((capacity - 1) & hash);
      if (e && e->next) {
        do {
          if (e->key.pData == key.pData) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  __forceinline bool GetAt(const BSFixedString &key, PipboyValue *&output) const {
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
  PipboyObject *GetObject(unsigned index) const { return static_cast<PipboyObject *>(data[index]); }
};

struct StackEntry {
  PipboyObject *object;
};
struct StackNode {
  StackNode *next, *prev;
  StackEntry *entry;
};
struct ItemEntry {
  struct Iterator {
    StackNode *node;
    Iterator(StackNode *n) : node(n) {}
    StackEntry *operator*() const { return node->entry; }
    bool operator!=(const Iterator &other) const { return node != other.node; }
    Iterator &operator++() {
      node = node->next;
      return *this;
    }
  };
  StackNode *head;
  Iterator begin() const { return head ? head->next : 0; }
  Iterator end() const { return head; }
};
struct ItemSlot {
  int key;
  ItemEntry *value;
  ItemSlot *next;
};

extern void FUN_141b107a0(unsigned &, unsigned, unsigned);
class ItemKernel {
public:
  unsigned flags, capacity, freeCount, lastFree;
  ItemSlot *sentinel;
  void *allocator;
  ItemSlot *entries;
  __forceinline ItemSlot *Find(int key) const {
    unsigned hash;
    FUN_141b107a0(hash, key, 0);
    ItemSlot *match = 0;
    if (entries) {
      ItemSlot *slot = entries + (hash & (capacity - 1));
      if (slot && slot->next) {
        do {
          if (slot->key == key) {
            match = slot;
            break;
          }
          slot = slot->next;
        } while (slot && slot != sentinel);
      }
    }
    return match;
  }
  __forceinline bool GetAt(int id, ItemEntry *&entry) const {
    ItemSlot *slot = Find(id);
    if (slot)
      entry = slot->value;
    return slot != 0;
  }
};
class BGSInventoryItem {
public:
  class Stack;
  void *object;
  Stack *stackData;
};
typedef const BGSInventoryItem::Stack *StackPtr;
struct UpdatedCardSlot {
  StackPtr key;
  UpdatedCardSlot *next;
};
extern UpdatedCardSlot DAT_1437845fc;
struct UpdatedCards;

extern void FUN_140c188d0(UpdatedCards *);
extern void FUN_140c1ba90(UpdatedCards *);
struct UpdatedCards {

  unsigned flags, capacity, freeCount, lastFree;
  UpdatedCardSlot *sentinel;
  void *allocator;
  UpdatedCardSlot *entries;
  UpdatedCards() : capacity(0), freeCount(0), lastFree(0), sentinel(&DAT_1437845fc), entries(0) {}
  ~UpdatedCards() { FUN_140c188d0(this); }
  static __forceinline unsigned Hash(StackPtr stack) {
    unsigned hash;
    FUN_141b10830(hash, (unsigned __int64)stack, 0);
    return hash;
  }
  __forceinline bool Contains(StackPtr stack) const {
    unsigned h = Hash(stack);
    if (entries) {
      UpdatedCardSlot *slot = entries + (h & (capacity - 1));
      if (slot && slot->next) {
        do {
          if (slot->key == stack)
            return true;
          slot = slot->next;
        } while (slot && slot != sentinel);
      }
    }
    return false;
  }
  __forceinline void Add(StackPtr stack) {
    size_t h = Hash(stack);
    for (;;) {
      if (entries) {
        unsigned mask = capacity - 1;
        UpdatedCardSlot *slot = entries + (h & mask);
        if (!slot->next) {
          --freeCount;
          slot->key = stack;
          slot->next = sentinel;
          return;
        }
        UpdatedCardSlot *probe = slot;
        do {
          if (probe->key == stack)
            return;
          probe = probe->next;
        } while (probe != sentinel);
        UpdatedCardSlot *spare = 0;
        if (freeCount) {
          unsigned cursor = lastFree;
          while (!spare) {
            cursor = (cursor - 1) & mask;
            UpdatedCardSlot *candidate = entries + cursor;
            if (!candidate->next)
              spare = candidate;
          }
          lastFree = cursor;
          --freeCount;
          UpdatedCardSlot *home = entries + (Hash(slot->key) & (capacity - 1));
          if (slot == home) {
            UpdatedCardSlot *next = slot->next;
            spare->key = stack;
            spare->next = next;
            slot->next = spare;
          } else {
            while (home->next != slot)
              home = home->next;
            memcpy_s(spare, sizeof(*spare), slot, sizeof(*slot));
            home->next = spare;
            slot->key = stack;
            slot->next = sentinel;
          }
          return;
        }
      }
      FUN_140c1ba90(this);
    }
  }
};

// The table pointer, hash and occupied entry follow the receiver.
// @f4-second-body 0x140c1c6c0
bool FUN_140c1c6c0(UpdatedCards *set, UpdatedCardSlot *entries, unsigned hash,
                   UpdatedCardSlot *entry) {
  bool inserted = false;
  if (entries) {
    unsigned index = hash & (set->capacity - 1);
    UpdatedCardSlot *slot = entries + index;
    if (!slot->next) {
      memcpy_s(slot, sizeof(*slot), entry, sizeof(*entry));
      slot->next = set->sentinel;
      --set->freeCount;
      inserted = true;
    } else {
      UpdatedCardSlot *spare = 0;
      // Growth doubles the capacity, so a displaced entry always has room.
      if (set->freeCount) {
        while (!spare) {
          set->lastFree = (set->lastFree - 1) & (set->capacity - 1);
          UpdatedCardSlot *candidate = entries + set->lastFree;
          if (!candidate->next)
            spare = candidate;
        }
        --set->freeCount;
      }
      UpdatedCardSlot *home = entries + (UpdatedCards::Hash(slot->key) & (set->capacity - 1));
      if (slot == home) {
        memcpy_s(spare, sizeof(*spare), entry, sizeof(*entry));
        spare->next = slot->next;
        slot->next = spare;
      } else {
        while (home->next != slot)
          home = home->next;
        memcpy_s(spare, sizeof(*spare), slot, sizeof(*slot));
        home->next = spare;
        memcpy_s(slot, sizeof(*slot), entry, sizeof(*entry));
        slot->next = set->sentinel;
      }
      inserted = true;
    }
  }
  return inserted;
}

// The receiver supplies the old table and its capacity.
// @f4-second-body 0x140c1ba90
void FUN_140c1ba90(UpdatedCards *set) {
  unsigned count = set->capacity;
  UpdatedCardSlot *old = set->entries;
  unsigned capacity = count ? count * 2 : 8;
  UpdatedCardSlot *entries = static_cast<UpdatedCardSlot *>(
      MemoryManager::Instance().Allocate(sizeof(UpdatedCardSlot) * capacity, 0, false));
  set->entries = entries;
  set->capacity = capacity;
  set->freeCount = capacity;
  set->lastFree = capacity;
  if (entries) {
    for (unsigned n = capacity; n; --n, ++entries)
      entries->next = 0;
  }
  if (old) {
    UpdatedCardSlot *slot = old;
    while (count--) {
      if (slot->next) {
        unsigned hash = UpdatedCards::Hash(slot->key);
        FUN_140c1c6c0(set, set->entries, hash, slot);
      }
      ++slot;
    }
    MemoryManager::Instance().Deallocate(old, false);
  }
}

// The entry cleanup receives the same slot for the key and value.
extern void FUN_140c1ac10(UpdatedCardSlot *, UpdatedCardSlot *);

// Occupied slots release their entries before the table storage is freed.
// @f4-second-body 0x140c188d0
void FUN_140c188d0(UpdatedCards *set) {
  UpdatedCardSlot *slot = set->entries;
  if (slot) {
    unsigned count = set->capacity;
    while (count--) {
      if (slot->next) {
        FUN_140c1ac10(slot, slot);
        slot->next = 0;
      }
      ++slot;
    }
    UpdatedCardSlot *storage = set->entries;
    MemoryManager::Instance().Deallocate(storage, false);
    set->capacity = 0;
    set->freeCount = 0;
    set->entries = 0;
    set->lastFree = 0;
  } else {
    set->capacity = 0;
    set->freeCount = 0;
    set->lastFree = 0;
  }
}

struct CardSet {
  void *tableState;
  UpdatedCards kernel;
};
class BGSInventoryInterface;
extern const BGSInventoryItem *FUN_1401a3650(const BGSInventoryInterface *, const unsigned &);
extern StackPtr FUN_1401a7c70(const BGSInventoryItem *, unsigned);
extern BGSInventoryInterface *DAT_1458d4980;
extern BSFixedString DAT_145a69340, DAT_145a69378, DAT_145a69380, DAT_145a69388, DAT_145a693d0;
extern const char DAT_142c4c18c[];
extern int FUN_1400431d0(char *, size_t, const char *, ...);
extern unsigned FUN_140c04260(const PipboyArray *);
extern void FUN_140c313d0(PipboyObject *, const BSFixedString &);
class PipboyInventoryData;

extern void FUN_140c0e590(PipboyInventoryData *, const BGSInventoryItem *, StackPtr,
                          PipboyObject *);
extern void FUN_140c0f980(PipboyInventoryData *, ENUM_FORM_ID);
class PipboyInventoryData {
  char dataGroupAndSinks[0xe8];
  PipboyObject &rInventoryObject;
  void *itemMapState;
  ItemKernel ItemEntries;
  void RepopulateItemCardOnSection(ENUM_FORM_ID aiItemtypeID);
};
// src: PC_PDB_2019 0x140c105b0
void PipboyInventoryData::RepopulateItemCardOnSection(ENUM_FORM_ID aiItemtypeID) {
  CardSet updatedItemCards;
  char arrayKeyChar[10];
  FUN_1400431d0(arrayKeyChar, sizeof(arrayKeyChar), DAT_142c4c18c, aiItemtypeID);
  BSFixedString arrayKey(arrayKeyChar);
  PipboyArray *items = rInventoryObject.Get<PipboyArray>(arrayKey);
  if (items) {
    for (unsigned i = 0; i < FUN_140c04260(items); ++i) {
      int id = items->GetObject(i)->Get<PipboyUInt>(DAT_145a69340)->value;
      if (!ItemEntries.Find(id))
        continue;
      // The first lookup established the key. No map mutation occurs between lookups.
      ItemEntry *pitemEntry;
      ItemEntries.GetAt(id, pitemEntry);
      for (ItemEntry::Iterator n = pitemEntry->begin(); n != pitemEntry->end(); ++n) {
        PipboyObject *object = (*n)->object;
        PipboyUInt *handleValue = object->Get<PipboyUInt>(DAT_145a69378);
        PipboyArray *indices = object->Get<PipboyArray>(DAT_145a69380);
        unsigned stackID = static_cast<PipboyUInt *>(indices->data[0])->value;
        unsigned handle = handleValue->value;
        const BGSInventoryItem *inventoryItem = FUN_1401a3650(DAT_1458d4980, handle);
        if (inventoryItem && inventoryItem->stackData) {
          StackPtr stack = FUN_1401a7c70(inventoryItem, stackID);
          if (stack && !updatedItemCards.kernel.Contains(stack)) {
            FUN_140c313d0(object, DAT_145a69388);
            FUN_140c313d0(object, DAT_145a693d0);
            FUN_140c0e590(this, inventoryItem, stack, object);
            updatedItemCards.kernel.Add(stack);
          }
        }
      }
    }
  }
  FUN_140c0f980(this, aiItemtypeID);
}
}   // namespace f4m_140c105b0
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
