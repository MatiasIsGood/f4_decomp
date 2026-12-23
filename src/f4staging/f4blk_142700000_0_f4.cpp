// src/f4staging/f4blk_142700000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x1427001f0
namespace f4m_1427001f0 {
class BSFixedString {
public:
  const void *entry;
  BSFixedString();
  BSFixedString(const BSFixedString &);
  ~BSFixedString();
  BSFixedString &operator=(const BSFixedString &);
  const char *QString() const;
  bool operator<=(const BSFixedString &rhs) const {
    const char *key = QString();
    return key <= rhs.QString();
  }
  bool operator==(const BSFixedString &rhs) const { return entry == rhs.entry; }
};
struct BSTObjectArenaScrapAlloc;
template <class Key> struct BSTScrapSet {
  struct Entry {
    Key key;
    Entry() {}
    Entry(const Entry &other) : key(other.key) {}
  };
};
template <class Key, class Value, class Entry, class Allocator,
          unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<BSFixedString, BSFixedString,
                       BSTScrapSet<BSFixedString>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false>
    StringScrapTree;

template <>
class BSTBTreePolicy<BSFixedString, BSFixedString,
                     BSTScrapSet<BSFixedString>::Entry,
                     BSTObjectArenaScrapAlloc, 128, false> {
  typedef BSFixedString Key;
  typedef BSTScrapSet<Key>::Entry Entry;
  enum { Half = 3, Capacity = 2 * Half };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned size;
  };
  static void ShiftRight(Node *, unsigned, unsigned);
  static void MoveToNode(Node *, unsigned, Node *, unsigned, unsigned);
  struct EntryAccum {
    Entry entry;
    Node *right;
    void AdoptNodeEntry(Node *, unsigned);
  };
  struct NoOpFunctor {};
  template <class Functor> struct PreviousValueInvokedDetect {
    Functor *visitor;
    unsigned countAdded;
  };
  Node *NewNode();
  template <class Visitor>
  bool InsertEntry(Node *, unsigned &, EntryAccum &, const Key &, const Key &,
                   Visitor &, bool);
};

// src: PC_PDB_2019 0x1427001f0
template <>
bool StringScrapTree::InsertEntry(
    Node *apNode, unsigned &aruiHeightModified, EntryAccum &arAccum,
    const Key &arKey, const Key &arValue,
    PreviousValueInvokedDetect<NoOpFunctor> &arPreviousValue,
    bool abRequireUnique) {
  const unsigned size = apNode->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    const unsigned mid = (lo + hi) >> 1;
    if (arKey <= apNode->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && apNode->keys[hi].key == arKey) {
    if (!abRequireUnique) {
      arPreviousValue.countAdded = 0;
      return true;
    }
    arPreviousValue.countAdded = 0;
    return false;
  }
  bool ok;
  {
    Node *child = apNode->children[hi];
    EntryAccum accum;
    accum.right = 0;
    if (child) {
      ok = InsertEntry(child, aruiHeightModified, accum, arKey, arValue,
                       arPreviousValue, abRequireUnique);

    } else {
      accum.entry.key = arKey;
      aruiHeightModified = 1;
    }
    if (aruiHeightModified) {
      if (size < Capacity) {
        ShiftRight(apNode, hi, size);
        new (apNode->keys + hi) Entry(accum.entry);
        apNode->children[hi + 1] = accum.right;
        apNode->size = size + 1;
        aruiHeightModified = 0;
      } else {
        Node *right = NewNode();
        if (hi < Half) {
          arAccum.AdoptNodeEntry(apNode, Half - 1);
          const unsigned moveCount = Half - 1 - hi;
          if (moveCount) {
            size_t bytes = moveCount * sizeof(Entry);
            memmove_s(apNode->keys + hi + 1, bytes, apNode->keys + hi, bytes);
            bytes = moveCount * sizeof(Node *);
            memmove_s(apNode->children + 2 + hi, bytes,
                      apNode->children + 1 + hi, bytes);
          }
          new (apNode->keys + hi) Entry(accum.entry);
          apNode->children[hi + 1] = accum.right;
          memcpy_s(right->keys, Half * sizeof(Entry), apNode->keys + Half,
                   Half * sizeof(Entry));
          memcpy_s(right->children + 1, Half * sizeof(Node *),
                   apNode->children + Half + 1, Half * sizeof(Node *));
        } else {
          unsigned dest = 0;
          const unsigned shift = hi - Half;
          if (shift) {
            arAccum.AdoptNodeEntry(apNode, Half);
            const unsigned prefix = shift - 1;
            MoveToNode(right, 0, apNode, Half + 1, prefix);
            new (right->keys + prefix) Entry(accum.entry);
            right->children[prefix + 1] = accum.right;
            dest = shift;
          } else {
            arAccum.entry.key = accum.entry.key;
            arAccum.right = accum.right;
          }
          if (dest < Half)
            MoveToNode(right, dest, apNode, Half + dest, Half - dest);
        }
        apNode->size = Half;
        right->size = Half;
        right->children[0] = arAccum.right;
        arAccum.right = right;
      }
      ok = true;
    }
  }
  return ok;
}
}   // namespace f4m_1427001f0

// @f4 0x142700560
namespace f4m_142700560 {
// Inserts a key into a B-tree; when the root splits, a new root holding the promoted entry is made.

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

struct BSTObjectArenaScrapAlloc
{
    void* Allocate(unsigned int size) const;

    void* unk00;
};

template <class Key>
struct BSTScrapSet
{
    struct Entry
    {
        Key key;
    };
};

template <class Key, class Value, class Entry, class Allocator, unsigned int NodeSize, unsigned int Flags>
class BSTBTreePolicy : public Allocator
{
public:
    struct Node
    {
        Entry entries[6];
        Node* children[7];
        uint32_t count;
    };

    struct EntryAccum
    {
        EntryAccum() : right(0) {}

        Entry entry;
        Node* right;
    };

    struct NoOpFunctor
    {
    };

    template <class Functor>
    struct PreviousValueInvokedDetect
    {
        PreviousValueInvokedDetect(Functor& f) : functor(f), added(1) {}

        Functor& functor;
        uint32_t added;
    };

private:
    Node* NewNode()
    {
        Node* node = freeList;
        if (node)
        {
            freeList = node->children[0];
        }
        else
        {
            node = static_cast<Node*>(this->Allocate(NodeSize));
            capacity += 6;
        }
        node->children[0] = 0;
        node->count = 0;
        return node;
    }

    template <class Functor>
    bool InsertEntry(Node*& root, const Key& key, const Value& value, Functor& functor, bool replace);

    template <class Functor>
    bool InsertEntry(Node* node, unsigned int& promoted, EntryAccum& accum, const Key& key, const Value& value, Functor& functor, bool replace);

    uint32_t size;
    uint32_t capacity;
    Node* root;
    Node* freeList;
};

// src: PC_PDB_2019 0x142700560
template <class Key, class Value, class Entry, class Allocator, unsigned int NodeSize, unsigned int Flags>
template <class Functor>
bool BSTBTreePolicy<Key, Value, Entry, Allocator, NodeSize, Flags>::InsertEntry(Node*& root, const Key& key, const Value& value, Functor& functor, bool replace)
{
    EntryAccum accum;
    unsigned int promoted = 0;
    Node* oldRoot = root;
    PreviousValueInvokedDetect<Functor> detect(functor);
    bool result = InsertEntry(oldRoot, promoted, accum, key, value, detect, replace);
    if (promoted)
    {
        Node* newRoot = NewNode();
        newRoot->count = 1;
        newRoot->children[0] = oldRoot;
        new (&newRoot->entries[0]) Entry(accum.entry);
        newRoot->children[1] = accum.right;
        root = newRoot;
    }
    size += detect.added;
    return result;
}

typedef BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0> FixedStringTreePolicy;

template bool FixedStringTreePolicy::InsertEntry<FixedStringTreePolicy::NoOpFunctor>(FixedStringTreePolicy::Node*&, const BSFixedString&, const BSFixedString&, FixedStringTreePolicy::NoOpFunctor&, bool);
}   // namespace f4m_142700560
