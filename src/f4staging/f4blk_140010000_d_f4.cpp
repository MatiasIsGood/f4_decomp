// src/f4staging/f4blk_140010000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>
#include "Setting.h"

// @f4 0x14001d380
namespace f4m_14001d380 {
struct BSFixedString {
  const char *entry;
  BSFixedString() { FUN_141b41ca0(); }
  BSFixedString(const BSFixedString &other) { FUN_141b41d70(other); }
  ~BSFixedString() { FUN_141b41e60(); }
  BSFixedString &operator=(const BSFixedString &other) {
    FUN_141b41ed0(other);
    return *this;
  }
  const char *FUN_141b41fe0() const;
  void FUN_141b41ca0();
  void FUN_141b41d70(const BSFixedString &);
  void FUN_141b41ed0(const BSFixedString &);
  void FUN_141b41e60();
};
struct Setting;
typedef Setting *Value;
struct TreeEntry {
  BSFixedString key;
  Value value;
  TreeEntry &operator=(const TreeEntry &other) {
    key = other.key;
    value = other.value;
    return *this;
  }
  TreeEntry() : key(), value(0) {}
  TreeEntry(const TreeEntry &rhs) : key(rhs.key), value(rhs.value) {}
};
struct Promotion;
struct TreePage {
  void putEntry(unsigned index, const Promotion &p);
  TreeEntry records[4];
  TreePage *children[5];
  unsigned count;
};
struct Tree;
struct Promotion {
  TreeEntry entry;
  TreePage *right;
  Promotion() : right(0) {}
};
struct InsertResult {
  TreeEntry *record;
  unsigned added;
};
extern void FUN_140022270(Promotion *, TreePage *, unsigned);
extern void FUN_1400246f0(TreePage *, unsigned, TreePage *, unsigned, unsigned);
extern TreePage *FUN_1400247e0(Tree *);
inline void TreePage::putEntry(unsigned index, const Promotion &p) {
  new (records + index) TreeEntry(p.entry);
  children[index + 1] = p.right;
}
extern void FUN_1400268e0(TreePage *, unsigned, unsigned);
// src: the key length, paired records, child array, and median split.
bool FUN_14001d380(Tree *tree, TreePage *page, unsigned &split,
                   Promotion &promoted, const BSFixedString &key,
                   const Value &value, InsertResult &result, bool unique) {
  unsigned index = 0;
  unsigned count = page->count;
  unsigned first = 0, last = count;
  if (count) {
    do {
      unsigned mid = (first + last) / 2;
      const char *incoming = key.FUN_141b41fe0();
      if (incoming <= page->records[mid].key.FUN_141b41fe0())
        last = mid;
      else
        first = mid + 1;
    } while (first < last);
    if (last < count && page->records[last].key.entry == key.entry) {
      result.added = 0;
      if (!unique) {
        page->records[last].value = value;
        return true;
      }
      return false;
    }
  }
  TreePage *child = page->children[last];
  Promotion next;
  bool success;
  if (child) {
    success =
        FUN_14001d380(tree, child, split, next, key, value, result, unique);
  } else {
    Value incoming = value;
    next.entry.key = key;
    next.entry.value = incoming;
    split = 1;
    success = true;
  }
  if (split) {
    if (count < 4) {
      FUN_1400268e0(page, last, count);
      page->putEntry(last, next);
      page->count = count + 1;
      split = 0;
    } else {
      TreePage *right = FUN_1400247e0(tree);
      if (last < 2) {
        FUN_140022270(&promoted, page, 1);
        unsigned move = 1 - last;
        if (move) {
          size_t bytes = move * sizeof(TreeEntry);
          memmove_s(page->records + last + 1, bytes, page->records + last,
                    bytes);
          bytes = move * sizeof(TreePage *);
          memmove_s(page->children + 2 + last, bytes, page->children + 1 + last,
                    bytes);
        }
        page->putEntry(last, next);
        memcpy_s(right->records, 2 * sizeof(TreeEntry), page->records + 2,
                 2 * sizeof(TreeEntry));
        memcpy_s(right->children + 1, 2 * sizeof(TreePage *),
                 page->children + 3, 2 * sizeof(TreePage *));
      } else {
        unsigned distance = last - 2;
        if (distance) {
          FUN_140022270(&promoted, page, 2);
          FUN_1400246f0(right, 0, page, 3, distance - 1);
          right->putEntry(distance - 1, next);
          index = distance;
        } else
          promoted = next;
        if (index < 2)
          FUN_1400246f0(right, index, page, 2 + index, 2 - index);
      }
      page->count = 2;
      right->count = 2;
      right->children[0] = promoted.right;
      promoted.right = right;
    }
    success = true;
  }
  return success;
}
}   // namespace f4m_14001d380

// @f4 0x14001d750
namespace f4m_14001d750 {
class BSFixedString;
extern BSFixedString* FUN_141b41ca0(BSFixedString*);
extern BSFixedString* FUN_141b41d70(BSFixedString*, const BSFixedString&);
extern void FUN_141b41e60(BSFixedString*);
class BSFixedString {
    const char* data;
public:
    BSFixedString() { FUN_141b41ca0(this); }
    BSFixedString(const BSFixedString& key) { FUN_141b41d70(this, key); }
    ~BSFixedString() { FUN_141b41e60(this); }
};

struct SettingMapEntry {
    BSFixedString key;
    Setting* value;
    SettingMapEntry() : value(0) {}
};
struct BSTObjectArenaHeapAlloc {};
extern bool FUN_14001d380(void *self, void * apNode, unsigned int & aruiHeightModified, void * arAccum, class BSFixedString const & arKey, class Setting * const & arValue, void * arPreviousValue, bool abRequireUnique);
extern void * FUN_141b13790(BSTObjectArenaHeapAlloc const *self, unsigned int auiSize);
template <class Key, class Value, class Entry, class Allocator, unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<BSFixedString, Setting*, SettingMapEntry,
                       BSTObjectArenaHeapAlloc, 128, false> SettingTree;
template <>
class BSTBTreePolicy<BSFixedString, Setting*, SettingMapEntry,
                     BSTObjectArenaHeapAlloc, 128, false> : public BSTObjectArenaHeapAlloc {
    typedef SettingMapEntry Entry;
    struct Node;
    struct EntryAccum { Entry entry; Node *right; EntryAccum() : right(0) {} };
    struct Node {
        Entry keys[4];
        Node *children[5];
        unsigned size;
        void SetFromAccum(unsigned auiIndex, const EntryAccum& arAccum) {
            new (keys + auiIndex) Entry(arAccum.entry);
            children[auiIndex + 1] = arAccum.right;
        }
    };
    struct NoOpFunctor {};
    template <class Visitor> struct PreviousValueInvokedDetect {
        Visitor &visitor;
        unsigned countAdded;
        PreviousValueInvokedDetect(Visitor& previous) : visitor(previous), countAdded(1) {}
    };
    unsigned uiActiveEntry, uiAllocatedSize;
    Node *pRoot, *pAvailNodes;
    Node* NewNode() {
        Node *root = pAvailNodes;
        if (root) {
            pAvailNodes = root->children[0];
        } else {
            root = static_cast<Node*>(FUN_141b13790(this, 128));
            uiAllocatedSize += 4;
        }
        root->children[0] = 0;
        root->size = 0;
        return root;
    }
    template <class Visitor>
    bool InsertEntry(Node *&arpNode, const BSFixedString &arKey, Setting* const &arValue,
                     Visitor &arPreviousValue, bool abRequireUnique);
};

template <>
// src: PC_PDB_2019 0x14001d750
bool SettingTree::InsertEntry(Node *&arpNode, const BSFixedString &arKey, Setting* const &arValue,
                          NoOpFunctor &arPreviousValue, bool abRequireUnique)
{
    EntryAccum accum;
    Node *oldRoot = arpNode;
    unsigned uiheightModified = 0;
    PreviousValueInvokedDetect<NoOpFunctor> pvhid(arPreviousValue);
    bool inserted = FUN_14001d380(this, oldRoot, uiheightModified, &accum,
                                  arKey, arValue, &pvhid, abRequireUnique);
    if (uiheightModified) {
        Node* root = NewNode();
        ++root->size;
        root->children[0] = oldRoot;
        root->SetFromAccum(0, accum);
        arpNode = root;
    }
    uiActiveEntry += pvhid.countAdded;
    return inserted;
}
}   // namespace f4m_14001d750
