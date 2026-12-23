// src/f4staging/f4blk_141ce0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>

// @f4 0x141cef130
namespace f4m_141cef130 {
struct TreeKey {
  unsigned file;
  unsigned extension;
  unsigned directory;
  unsigned entry;
  TreeKey(const TreeKey &key)
      : file(key.file), extension(key.extension), directory(key.directory), entry(key.entry) {}
  void copyFrom(const TreeKey &source) {
    memcpy_s(this, sizeof(*this), &source, sizeof(source));
  }
};

struct ArchiveTreePage {
  TreeKey keys[84];
  ArchiveTreePage *children[85];
  unsigned char reserved[20];
  unsigned count;
};
typedef ArchiveTreePage TreePage;

extern void FUN_141ced3e0(TreePage *, unsigned dest, const TreePage *,
                          unsigned first, unsigned count);
extern void FUN_141ced210(TreePage *, unsigned first, unsigned dest,
                          unsigned count);
extern void FUN_141cee610(TreePage *, unsigned first, unsigned last);

extern "C" void *DAT_142c18048;

bool FUN_141cef130(TreePage * __restrict right, TreePage *page, const TreeKey &key,
                   TreePage *child, unsigned index, TreePage *parent,
                   unsigned parentChild) {
  const unsigned capacity = 84;
  unsigned oldCount = right->count;
  bool room = oldCount < capacity;
  if (room) {
    unsigned middle = (oldCount + capacity) / 2;
    unsigned transfer = capacity - middle;
    unsigned retained = middle + 1;
    FUN_141ced210(right, 0, transfer, oldCount);
    right->children[transfer] = right->children[0];
    (right->keys + transfer)[-1].copyFrom(parent->keys[parentChild]);
    if (index < retained) {
      FUN_141ced3e0(right, 0, page, retained, transfer - 1);
      right->children[0] = page->children[retained];
      (parent->keys + parentChild)->copyFrom(page->keys[middle]);
      FUN_141cee610(page, index, middle);
      new (page->keys + index) TreeKey(key);
      page->children[index + 1] = child;
    } else if (retained == index) {
      new (parent->keys + parentChild) TreeKey(key);
      FUN_141ced3e0(right, 0, page, retained, transfer - 1);
      right->children[0] = child;
    } else {
      unsigned slot = index - retained - 1;
      (parent->keys + parentChild)->copyFrom(page->keys[retained]);
      right->children[0] = page->children[retained + 1];
      FUN_141ced3e0(right, 0, page, retained + 1, slot);
      new (right->keys + slot) TreeKey(key);
      right->children[slot + 1] = child;
      FUN_141ced3e0(right, slot + 1, page, index, capacity - index);
    }
    page->count = retained;
    right->count = oldCount + transfer;
  }
  return room;
}
}   // namespace f4m_141cef130

// @f4 0x141cef390
namespace f4m_141cef390 {
bool FUN_141cef390(uint8_t *a1,uint8_t *a2,uint32_t a3,uint32_t *a4)
{
    uint32_t v1;
    uint8_t *_Dst;
    uint32_t v2;
    struct { uint64_t v; } w_v3;

    if (a3 < (*(uint32_t *)(a1 + 0x7fc) & 0x7fffffff)) {
        v1 = (*(uint32_t *)(a1 + 0x7fc) & 0x7fffffff) - 1;
        w_v3.v = (uint64_t)a3;
        *(uint32_t *)a2 = *(uint32_t *)(a1 + w_v3.v * 0x18);
        _Dst = a1 + w_v3.v * 0x18;
        *(uint32_t *)(a2 + 4) = *(uint32_t *)(a1 + w_v3.v * 0x18 + 4);
        *(uint32_t *)(a2 + 8) = *(uint32_t *)(_Dst + 8);
        *(uint32_t *)(a2 + 0xc) = *(uint32_t *)(_Dst + 0xc);
        *(uint64_t *)(a2 + 0x10) = *(uint64_t *)(_Dst + 0x10);
        if (v1 - a3 != 0) {
            v2 = (v1 - a3) * 0x18;
            memmove_s(_Dst,(uint64_t)v2,_Dst + 0x18,(uint64_t)v2);
        }
        *(uint32_t *)(a1 + 0x7fc) = v1 | 0x80000000;
        *a4 = (uint32_t)(v1 < 0x2a);
        return true;
    }
    return false;
}
}   // namespace f4m_141cef390

// @f4 0x141cef440
namespace f4m_141cef440 {
namespace BSResource
{
// src: PC_PDB_2019 BSResource::FileID
struct FileID
{
    unsigned int uiFile;
    unsigned int uiExt;
    unsigned __int64 value() const { return uiFile | (static_cast<unsigned __int64>(uiExt) << 32); }
    void setValue(unsigned __int64 v) { uiFile = static_cast<unsigned int>(v); uiExt = static_cast<unsigned int>(v >> 32); }
};
// src: PC_PDB_2019 BSResource::ID
struct ID : FileID
{
    unsigned int uiDir;
    ID& operator=(const ID& other)
    {
        uiDir = other.uiDir;
        setValue(other.value());
        return *this;
    }
};
}
class BSTextureArray
{
public:
    class MasterTexture
    {
    public:
        struct IDToVirtualEntry
        {
            BSResource::ID ID;
            unsigned int uiVirtualIndex;
        };
    };
};
namespace BSBTreeFile
{
template<class Entry, class Key, int PageSize>
struct PGFSEDL
{
    struct LeafNode
    {
        Entry EntryA[126];
        char m_pageTail[28];
        unsigned int m_count : 31;
        unsigned int m_dirty : 1;
    };
    static bool TryRemoveAt(LeafNode* __restrict apNode, Entry& arPrev, unsigned int auiPos, unsigned int& aruiUnderflow);
};
// src: PC_PDB_2019 0x141cef440
template<>
bool PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>::TryRemoveAt(LeafNode* __restrict apNode, BSTextureArray::MasterTexture::IDToVirtualEntry& arPrev, unsigned int auiPos, unsigned int& aruiUnderflow)
{
    const unsigned int count = apNode->m_count;
    if (auiPos < count)
    {
        const unsigned int remaining = count - 1;
        BSTextureArray::MasterTexture::IDToVirtualEntry* entry = &apNode->EntryA[auiPos];
        arPrev = *entry;
        const unsigned int tail = remaining - auiPos;
        if (tail)
            {
            const unsigned int bytes = tail * sizeof(arPrev);
            memmove_s(entry, bytes, entry + 1, bytes);
        }
        apNode->m_count = remaining;
        apNode->m_dirty = 1;
        aruiUnderflow = remaining < 63;
        return true;
    }
    return false;
}
}
}   // namespace f4m_141cef440

// @f4 0x141cef5b0
namespace f4m_141cef5b0 {
struct LeafKey {
    unsigned words[4];
};

struct LeafRecord {
    LeafKey key;
    unsigned __int64 value;
};

struct LeafPage {
    enum { capacity = 84 };
    LeafRecord records[capacity];
    unsigned char reserved[28];
    unsigned countAndType;

    unsigned count() const { return countAndType & 0x7fffffff; }
    void setCount(unsigned n) { countAndType = 0x80000000u | n; }

    void copy(unsigned dest, const LeafPage* source, unsigned first, unsigned n) {
        if (n) {
            unsigned bytes = n * static_cast<unsigned>(sizeof(LeafRecord));
            memcpy_s(records + dest, bytes, source->records + first, bytes);
        }
    }

    void shift(unsigned dest, unsigned first, unsigned n) {
        if (n) {
            unsigned bytes = n * static_cast<unsigned>(sizeof(LeafRecord));
            memmove_s(records + dest, bytes, records + first, bytes);
        }
    }
};

enum ChangedSibling { Unchanged, Left, Right };

LeafPage* FUN_141cef5b0(LeafPage* left, LeafPage* right, LeafPage* leaf,
                        LeafKey* separators, unsigned child, ChangedSibling& changed)
{
    const unsigned leftCount = left ? left->count() : 0;
    const unsigned rightCount = right ? right->count() : 0;
    const unsigned leafCount = leaf->count();
    LeafPage* released = 0;
    if (rightCount > LeafPage::capacity / 2) {
        separators[child] = right->records[0].key;
        leaf->copy(leafCount, right, 0, 1);
        const unsigned remaining = rightCount - 1;
        right->shift(0, 1, remaining);
        right->setCount(remaining);
        leaf->setCount(leafCount + 1);
        changed = Right;
    } else if (leftCount > LeafPage::capacity / 2) {
        const unsigned remaining = leftCount - 1;
        leaf->shift(1, 0, leafCount);
        leaf->copy(0, left, remaining, 1);
        left->setCount(remaining);
        leaf->setCount(leafCount + 1);
        separators[child - 1] = left->records[remaining - 1].key;
        changed = Left;
    } else if (rightCount) {
        leaf->copy(leafCount, right, 0, rightCount);
        leaf->setCount(leafCount + rightCount);
        released = right;
    } else if (leftCount) {
        left->copy(leftCount, leaf, 0, leafCount);
        left->setCount(leftCount + leafCount);
        changed = Left;
        released = leaf;
    }
    return released;
}
}   // namespace f4m_141cef5b0

// @f4 0x141cef7e0
namespace f4m_141cef7e0 {
namespace BSResource {
struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct ID : public FileID {
    ID& operator=(const ID& arID) {
        uiDir = arID.uiDir;
        const uint64_t uiKey = (static_cast<uint64_t>(arID.uiExt) << 32) | arID.uiFile;
        uiFile = static_cast<uint32_t>(uiKey);
        uiExt = static_cast<uint32_t>(uiKey >> 32);
        return *this;
    }

    uint32_t uiDir;
};
}  // namespace BSResource

namespace BSTextureArray {
class MasterTexture {
public:
    struct IDToVirtualEntry {
        BSResource::ID ID;             // 0x00
        uint32_t uiVirtualIndex;       // 0x0c
    };
};
}  // namespace BSTextureArray

namespace BSBTreeFile {

template <class Key, uint32_t PAGE_SIZE>
struct PageBasics {
    // An interior page: the separating keys, then the child pages, then the key count.
    struct InteriorNode {
        Key KeyA[(PAGE_SIZE - 16) / (sizeof(Key) + 8)];
        uint64_t ChildA[(PAGE_SIZE - 16) / (sizeof(Key) + 8) + 1];
        uint32_t uiReserved;
        uint32_t uiFlags;
    };
};

template <class Entry, class Key, uint32_t PAGE_SIZE>
struct PGFSEDL : public PageBasics<Key, PAGE_SIZE> {
    typedef typename PageBasics<Key, PAGE_SIZE>::InteriorNode InteriorNode;
    typedef Entry EntryType;

    enum {
        MAX_ENTRIES = (PAGE_SIZE - 4) / sizeof(Entry),
        MIN_ENTRIES = MAX_ENTRIES / 2
    };

    // A leaf page: the entries, then the entry count with the leaf bit on top.
    struct LeafNode {
        uint32_t GetCount() const { return uiFlags & 0x7FFFFFFF; }
        void SetCount(uint32_t auiCount) { uiFlags = auiCount | 0x80000000; }

        Entry EntryA[MAX_ENTRIES];
        uint8_t Pad[PAGE_SIZE - 4 - MAX_ENTRIES * sizeof(Entry)];
        uint32_t uiFlags;
    };

    static LeafNode* Underflow(LeafNode* __restrict apLeft, LeafNode* __restrict apRight, LeafNode* __restrict apNode,
                               InteriorNode* __restrict apParent, uint32_t auiPos, uint32_t& aruiRemoved);

private:
    static void MoveToNode(LeafNode* __restrict apDest, uint32_t auiDestPos, LeafNode* __restrict apSource, uint32_t auiSourcePos,
                           uint32_t auiCount) {
        if (auiCount) {
            const uint32_t uiSize = auiCount * sizeof(Entry);
            memcpy_s(&apDest->EntryA[auiDestPos], uiSize, &apSource->EntryA[auiSourcePos], uiSize);
        }
    }
};

}  // namespace BSBTreeFile

typedef BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048> TexturePolicy;

// src: PC_PDB_2019 0x141cef7e0
// Rebalances a leaf that fell below half full: borrow an entry from a sibling with spares, or merge with one and return
// the emptied page.
template <>
TexturePolicy::LeafNode* TexturePolicy::Underflow(LeafNode* __restrict apLeft, LeafNode* __restrict apRight, LeafNode* __restrict apNode,
                                                  InteriorNode* __restrict apParent, uint32_t auiPos, uint32_t& aruiRemoved) {
    uint32_t uiLeft = apLeft ? apLeft->GetCount() : 0;
    uint32_t uiRight = apRight ? apRight->GetCount() : 0;
    uint32_t uiNode = apNode->GetCount();
    LeafNode* pResult = nullptr;
    if (uiRight > MIN_ENTRIES) {
        apParent->KeyA[auiPos] = apRight->EntryA[0].ID;
        MoveToNode(apNode, uiNode, apRight, 0, 1);
        const uint32_t uiRightCount = uiRight - 1;
        if (uiRightCount) {
            const uint32_t uiSize = uiRightCount * sizeof(EntryType);
            memmove_s(&apRight->EntryA[0], uiSize, &apRight->EntryA[1], uiSize);
        }
        apRight->SetCount(uiRightCount);
        apNode->SetCount(uiNode + 1);
        aruiRemoved = 2;
    } else if (uiLeft > MIN_ENTRIES) {
        const uint32_t uiLeftCount = uiLeft - 1;
        if (uiNode) {
            const uint32_t uiSize = uiNode * sizeof(EntryType);
            memmove_s(&apNode->EntryA[1], uiSize, &apNode->EntryA[0], uiSize);
        }
        MoveToNode(apNode, 0, apLeft, uiLeftCount, 1);
        apLeft->SetCount(uiLeftCount);
        apNode->SetCount(uiNode + 1);
        apParent->KeyA[auiPos - 1] = apLeft->EntryA[uiLeftCount - 1].ID;
        aruiRemoved = 1;
    } else if (uiRight) {
        MoveToNode(apNode, uiNode, apRight, 0, uiRight);
        apNode->SetCount(uiNode + uiRight);
        pResult = apRight;
    } else if (uiLeft) {
        MoveToNode(apLeft, uiLeft, apNode, 0, uiNode);
        apLeft->SetCount(uiNode + uiLeft);
        aruiRemoved = 1;
        pResult = apNode;
    }
    return pResult;
}
}   // namespace f4m_141cef7e0

// @f4 0x141cefa00
namespace f4m_141cefa00 {
struct TreeKey {
    unsigned file;
    unsigned extension;
    unsigned directory;
    void copyFrom(const TreeKey& source) {
        memcpy_s(this, sizeof(*this), &source, sizeof(source));
    }
};

struct SlotTable141cee430 {
    TreeKey keys[100];
    SlotTable141cee430* children[101];
    unsigned char reserved[36];
    unsigned count;
    void Remove(unsigned first, unsigned last);
};
typedef SlotTable141cee430 TreePage;

extern void FUN_141cee590(TreePage*, unsigned first, unsigned last);
extern void FUN_141ced340(TreePage*, unsigned dest, const TreePage*, unsigned first, unsigned count);

enum ChangedSibling { NoSibling, LeftSibling, RightSibling };

TreePage* FUN_141cefa00(TreePage* left, TreePage* right, TreePage* page, unsigned child,
                        TreePage* parent, unsigned parentChild, ChangedSibling& changed)
{
    unsigned leftCount = left ? left->count : 0;
    unsigned rightCount = right ? right->count : 0;
    unsigned count = page->count;
    unsigned index = child - 1;
    TreePage* retired = 0;
    if (rightCount > 50) {
        unsigned last = rightCount - 1;
        unsigned tail = count - index - 1;
        if (tail) {
            unsigned keyBytes = tail * unsigned(sizeof(TreeKey));
            unsigned childBytes = tail * unsigned(sizeof(TreePage*));
            memmove_s(page->keys + index, keyBytes, page->keys + index + 1, keyBytes);
            memmove_s(page->children + index + 1, childBytes, page->children + index + 2, childBytes);
        }
        (page->keys + count)[-1].copyFrom(parent->keys[parentChild]);
        page->children[count] = right->children[0];
        parent->keys[parentChild].copyFrom(right->keys[0]);
        right->children[0] = right->children[1];
        right->Remove(0, last);
        right->count = last;
        changed = RightSibling;
    } else if (leftCount > 50) {
        unsigned last = leftCount - 1;
        unsigned separator = parentChild - 1;
        FUN_141cee590(page, 0, index);
        page->children[1] = page->children[0];
        page->keys[0].copyFrom(parent->keys[separator]);
        page->children[0] = left->children[leftCount];
        parent->keys[separator].copyFrom(left->keys[last]);
        left->count = last;
        changed = LeftSibling;
    } else if (rightCount) {
        page->Remove(index, count - 1);
        (page->keys + count)[-1].copyFrom(parent->keys[parentChild]);
        page->children[count] = right->children[0];
        FUN_141ced340(page, count, right, 0, rightCount);
        page->count = count + rightCount;
        retired = right;
    } else if (leftCount) {
        unsigned dest = leftCount + 1;
        left->keys[leftCount].copyFrom((parent->keys + parentChild)[-1]);
        left->children[dest] = page->children[0];
        FUN_141ced340(left, dest, page, 0, index);
        FUN_141ced340(left, dest + index, page, child, count - child);
        left->count = leftCount + count;
        changed = LeftSibling;
        retired = page;
    }
    return retired;
}
}   // namespace f4m_141cefa00

// @f4 0x141cefd20
namespace f4m_141cefd20 {
struct ArchiveKey16 {
    unsigned file;
    unsigned extension;
    unsigned directory;
    unsigned entry;
    void copyFrom(const ArchiveKey16& source) {
        memcpy_s(this, sizeof(*this), &source, sizeof(source));
    }
};

struct ArchiveIndexPage84 {
    ArchiveKey16 keys[84];
    ArchiveIndexPage84* children[85];
    unsigned char reserved[20];
    unsigned count;
};
typedef ArchiveIndexPage84 TreePage;

extern void FUN_141cee4b0(TreePage*, unsigned first, unsigned last);
extern void FUN_141cee610(TreePage*, unsigned first, unsigned last);
extern void FUN_141ced3e0(TreePage*, unsigned dest, const TreePage*, unsigned first, unsigned count);

enum ChangedSibling { NoSibling, LeftSibling, RightSibling };

TreePage* FUN_141cefd20(TreePage* left, TreePage* right, TreePage* page, unsigned child,
                        TreePage* parent, unsigned parentChild, ChangedSibling& changed)
{
    unsigned leftCount = left ? left->count : 0;
    unsigned rightCount = right ? right->count : 0;
    unsigned count = page->count;
    unsigned index = child - 1;
    TreePage* retired = 0;
    if (rightCount > 42) {
        unsigned last = rightCount - 1;
        unsigned tail = count - index - 1;
        if (tail) {
            unsigned keyBytes = tail * unsigned(sizeof(ArchiveKey16));
            unsigned childBytes = tail * unsigned(sizeof(TreePage*));
            memmove_s(page->keys + index, keyBytes, page->keys + index + 1, keyBytes);
            memmove_s(page->children + index + 1, childBytes, page->children + index + 2, childBytes);
        }
        (page->keys + count)[-1].copyFrom(parent->keys[parentChild]);
        page->children[count] = right->children[0];
        parent->keys[parentChild].copyFrom(right->keys[0]);
        right->children[0] = right->children[1];
        FUN_141cee4b0(right, 0, last);
        right->count = last;
        changed = RightSibling;
    } else if (leftCount > 42) {
        unsigned last = leftCount - 1;
        unsigned separator = parentChild - 1;
        FUN_141cee610(page, 0, index);
        page->children[1] = page->children[0];
        page->keys[0].copyFrom(parent->keys[separator]);
        page->children[0] = left->children[leftCount];
        parent->keys[separator].copyFrom(left->keys[last]);
        left->count = last;
        changed = LeftSibling;
    } else if (rightCount) {
        FUN_141cee4b0(page, index, count - 1);
        (page->keys + count)[-1].copyFrom(parent->keys[parentChild]);
        page->children[count] = right->children[0];
        FUN_141ced3e0(page, count, right, 0, rightCount);
        page->count = count + rightCount;
        retired = right;
    } else if (leftCount) {
        unsigned dest = leftCount + 1;
        left->keys[leftCount].copyFrom((parent->keys + parentChild)[-1]);
        left->children[dest] = page->children[0];
        FUN_141ced3e0(left, dest, page, 0, index);
        FUN_141ced3e0(left, dest + index, page, child, count - child);
        left->count = leftCount + count;
        changed = LeftSibling;
        retired = page;
    }
    return retired;
}
}   // namespace f4m_141cefd20
