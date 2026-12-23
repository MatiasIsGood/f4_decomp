#include "BSFixedString.h"
#include "Setting.h"
#include <new>

extern BSFixedString *FUN_141b41ca0(BSFixedString *);
extern BSFixedString *FUN_141b41d40(BSFixedString *, const char *);
extern BSFixedString *FUN_141b41d70(BSFixedString *, const BSFixedString &);
extern void FUN_141b41e60(BSFixedString *);
extern const char *FUN_141b41fe0(const BSFixedString *);
class SettingKey : public BSFixedString {
  public:
    SettingKey() { FUN_141b41ca0(this); }
    explicit SettingKey(const char *text) { FUN_141b41d40(this, text); }
    SettingKey(const SettingKey &key) { FUN_141b41d70(this, key); }
    ~SettingKey() { FUN_141b41e60(this); }
    const char *QString() const { return FUN_141b41fe0(this); }
};

struct SettingMapEntry {
    SettingKey key;
    Setting *value;
    SettingMapEntry() : value(0) {}
};

struct BSTObjectArenaHeapAlloc {
    void *Allocate(unsigned size) const;
};

class SettingTree : public BSTObjectArenaHeapAlloc {
  public:
    struct Node {
        SettingMapEntry entries[4];
        Node *children[5];
        unsigned size;
    };
    struct EntryAccum {
        SettingMapEntry entry;
        Node *right;
        EntryAccum() : right(0) {}
    };
    struct NoOpFunctor {};
    struct PreviousValueInvokedDetect {
        NoOpFunctor &previous;
        unsigned countAdded;
        PreviousValueInvokedDetect(NoOpFunctor &f) : previous(f), countAdded(1) {}
    };
    unsigned uiActiveEntry;
    unsigned uiAllocatedSize;
    Node *pRoot;
    Node *pAvailNodes;
};
extern bool FUN_14001d380(SettingTree *, SettingTree::Node *, unsigned &, SettingTree::EntryAccum &,
                          const BSFixedString &, Setting *const &, SettingTree::PreviousValueInvokedDetect &,
                          bool);

struct SettingTreeStorage {
    void *vtable;
    SettingTree policy;
};
struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

template <>
// src: PC_PDB_2019 0x140021ea0
void SettingCollectionMap<Setting>::Add(Setting *apSetting) {
    MemoryContext context(99);
    if (apSetting && apSetting->pKey) {
        SettingKey key(apSetting->pKey);
        SettingTree &tree = reinterpret_cast<SettingTreeStorage *>(Settings)->policy;
        SettingTree::Node *node = tree.pRoot;
        while (node) {
            unsigned low = 0;
            unsigned count = node->size;
            unsigned high = count;
            while (low < high) {
                unsigned mid = (low + high) >> 1;
                const char *search = key.QString();
                if (search <= node->entries[mid].key.QString())
                    high = mid;
                else
                    low = mid + 1;
            }
            if (high < count && node->entries[high].key.pData == key.pData)
                break;
            node = node->children[high];
        }
        if (!node) {
            SettingTree::NoOpFunctor previous;
            if (!tree.pRoot) {
                SettingTree::Node *node = tree.pAvailNodes;
                if (node)
                    tree.pAvailNodes = node->children[0];
                else {
                    node = static_cast<SettingTree::Node *>(tree.Allocate(128));
                    tree.uiAllocatedSize += 4;
                }
                node->children[0] = 0;
                node->size = 0;
                tree.pRoot = node;
                tree.pRoot->children[0] = 0;
            }
            SettingTree::EntryAccum accum;
            SettingTree::Node *oldRoot = tree.pRoot;
            unsigned heightModified = 0;
            SettingTree::PreviousValueInvokedDetect detector(previous);
            FUN_14001d380(&tree, oldRoot, heightModified, accum, key, apSetting, detector, false);
            if (heightModified) {
                SettingTree::Node *node = tree.pAvailNodes;
                if (node)
                    tree.pAvailNodes = node->children[0];
                else {
                    node = static_cast<SettingTree::Node *>(tree.Allocate(128));
                    tree.uiAllocatedSize += 4;
                }
                node->children[0] = 0;
                node->size = 0;

                ++node->size;
                node->children[0] = oldRoot;
                new (node->entries) SettingMapEntry(accum.entry);
                node->children[1] = accum.right;
                tree.pRoot = node;
            }
            tree.uiActiveEntry += detector.countAdded;
        }
    }
}
