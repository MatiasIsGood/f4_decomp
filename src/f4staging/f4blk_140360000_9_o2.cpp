// src/f4staging/f4blk_140360000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>

// @f4 0x140369050
namespace f4m_140369050 {
struct HeapObject {
    uint8_t field_00[0x18];
    void* field_18;
    void* field_20;
    uint32_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(char* heap, int* state);
void* FUN_141b0efd0(char* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b6cfb0(HeapObject* object, void* argument);

// Allocates a heap object, initialises its base and clears its trailing fields.
HeapObject* FUN_140369050(void* owner, void* argument)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    HeapObject* object = static_cast<HeapObject*>(FUN_141b0efd0(&DAT_1438cc980, sizeof(HeapObject), 0, false));
    if (object) {
        FUN_141b6cfb0(object, argument);
        object->field_18 = 0;
        object->field_20 = 0;
        object->field_28 = 0;
        return object;
    }
    return 0;
}
}   // namespace f4m_140369050

// @f4 0x1403690d0
namespace f4m_1403690d0 {
struct Result1;

struct Result1
{
	char pad00[0x18];
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned int u30;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);
void FUN_141b6cfb0(Result1*, unsigned __int64);

Result1* FUN_1403690d0(void*, unsigned __int64 auiArg1)
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x38, 0, false));
	if (r1)
	{
	FUN_141b6cfb0(r1, auiArg1);
	r1->u18 = 0;
	r1->u20 = 0;
	r1->u28 = 0;
	r1->u30 = 0;
	return r1;
	}
	return r1;
}
}   // namespace f4m_1403690d0

// @f4 0x1403693c0
namespace f4m_1403693c0 {
bool FUN_140369c60(uint64_t object, uint64_t source, uint64_t value, uint64_t context, uint32_t count, uint32_t flags);
void FUN_140369780(uint64_t object, uint64_t source, uint64_t value, uint64_t context, uint32_t count, uint32_t flags);

void FUN_1403693c0(uint64_t object, uint64_t source, uint64_t value, uint64_t context, uint32_t count, uint32_t flags)
{
    if (!FUN_140369c60(object, source, value, context, count, flags))
        FUN_140369780(object, source, value, context, count, flags);
}
}   // namespace f4m_1403693c0

// @f4 0x1403694a0
namespace f4m_1403694a0 {
// src: PC_PDB_2019 0x1403694a0

namespace BGSCombinedCellGeometryDB {
class CDXInfoKey {
public:
    unsigned __int64 HighBits;
    unsigned __int64 LowBits;

    bool operator==(const CDXInfoKey& o) const { return (HighBits == o.HighBits) & (LowBits == o.LowBits); }
    bool operator<(const CDXInfoKey& o) const { return ((LowBits < o.LowBits) & (HighBits == o.HighBits)) | (HighBits < o.HighBits); }
};
namespace CDX {
class Pager;
}
}

// The tree, its pages and cursor are private stand-ins for the templated game types.
struct CellPage {
    BGSCombinedCellGeometryDB::CDXInfoKey keys[170];
    unsigned __int64 children[170];
    unsigned uiPad[3];
    unsigned uiCount;
};

struct CellLeafNode;

bool FUN_1403704a0(const CellLeafNode* apLeaf, const BGSCombinedCellGeometryDB::CDXInfoKey& arKey, unsigned& auiPosOut);

struct CellPageEntry {
    CellPage* pPage;
    unsigned __int64 uiPageIndex;
};

struct CellCursor {
    CellPageEntry PageA[3];
    unsigned uiPosA[3];
    unsigned uiDepth;
};

struct CellBPTree {
    void* pFPol;
    CellPage* pRoot;
    unsigned __int64 uiRootPageIndex;
    unsigned uiActive;
    unsigned uiDepth;
};

bool FUN_1403694a0(const CellBPTree* self, CellCursor& arCursor, const BGSCombinedCellGeometryDB::CDXInfoKey& arKey)
{
    unsigned i = 0;
    bool found = false;
    if (arCursor.PageA[0].pPage != self->pRoot) {
        arCursor.PageA[0].pPage = self->pRoot;
        arCursor.PageA[0].uiPageIndex = self->uiRootPageIndex;
    }
    do {
        CellPage* pPage = arCursor.PageA[i].pPage;
        CellPage* pNode = (pPage->uiCount & 0x80000000) ? 0 : pPage;
        if (pNode) {
            unsigned lo = 0;
            unsigned hi = pNode->uiCount;
            while (lo < hi) {
                unsigned mid = (lo + hi) >> 1;
                const BGSCombinedCellGeometryDB::CDXInfoKey& k = pNode->keys[mid];
                if (arKey == k) {
                    hi = mid;
                    break;
                }
                if (arKey < k) {
                    hi = mid;
                } else {
                    lo = mid + 1;
                }
            }
            arCursor.uiPosA[i] = hi;
            ++i;
            const unsigned __int64& child = pNode->children[hi];
            if (arCursor.PageA[i].uiPageIndex != child) {
                arCursor.PageA[i].pPage = (CellPage*)child;
                arCursor.PageA[i].uiPageIndex = child;
            }
        } else {
            found = FUN_1403704a0((const CellLeafNode*)pPage, arKey, arCursor.uiPosA[i]);
            ++i;
        }
    } while (i < self->uiDepth);
    arCursor.uiDepth = i;
    return found;
}
}   // namespace f4m_1403694a0

// @f4 0x140369600
namespace f4m_140369600 {
// Source: disassembly of 0x140369600 + library pdb_class (BPTree<...,3>, Cursor, Cursor::PageEntry, PagePtr, CDXInfoKey, PGFSEDL::LeafNode, PageBasics::InteriorNode, MemoryPager, CDX::Pager, BSIntToType<1>) + pdb_function 0x140369600 (params arCursor/arEntry/arPrevious/abKeyFound, locals uinewPage/keysplit) + map callee names

// bscoretypes.h
template <int N>
struct BSIntToType {
};

// Layouts below: PC_PDB_2019 class layouts (bgscombinedcellgeometrydb.cpp, bstbtreefile.h)
namespace BGSCombinedCellGeometryDB {
class CDXInfoKey {
public:
    CDXInfoKey() : HighBits(0), LowBits(0) {}
    // src: reasoned (member-wise copy as the disasm of 0x140369600 shows; Q14: a user copy-assign keeps the game's register seats)
    CDXInfoKey& operator=(const CDXInfoKey& arKey)
    {
        HighBits = arKey.HighBits;
        LowBits = arKey.LowBits;
        return *this;
    }

    uint64_t HighBits;   // 0x00
    uint64_t LowBits;    // 0x08
};
}

namespace BSBTreeFile {
class MemoryPager {
public:
    bool AllocatePage(void*& apPage, uint64_t& auiPageIndex);

    uint32_t uiPageSize;   // 0x00
};

template <class Key, unsigned int PageSize>
struct PageBasics {
    struct InteriorNode;
};

template <class Key, class Value, unsigned int PageSize>
struct PGFSEDL : public PageBasics<Key, PageSize> {
    struct LeafNode {
        Value EntryA[PageSize / 16 - 2];   // 0x000 (4064 bytes)
    };

    static bool TryInsertAt(LeafNode* apNode, const Key& arEntry, uint32_t auiPos);
    static void InsertSplit(LeafNode* __restrict apNewNode, LeafNode* __restrict apNode, const Key& arEntry, uint32_t auiPos, Key& akeysplit);
};

template <class Pager, class Policy, unsigned int Depth>
class BPTree : public Policy {
public:
    class PagePtr {
    public:
        union {
            typename Policy::InteriorNode* pIN;
            typename Policy::LeafNode* pLN;
            void* pV;
        };
    };

    struct Cursor {
        struct PageEntry {
            PagePtr pPage;          // 0x00
            uint64_t uiPageIndex;   // 0x08
        };

        PageEntry PageA[Depth];     // 0x00
        uint32_t uiPosA[Depth];     // 0x30
        uint32_t uiDepth;           // 0x3c
    };

    bool CursorInsertAt(Cursor& arCursor, const BGSCombinedCellGeometryDB::CDXInfoKey& arEntry, BGSCombinedCellGeometryDB::CDXInfoKey& arPrevious, bool abKeyFound);

private:
    bool CursorBalancedInsert(Cursor& arCursor, typename Policy::LeafNode* apNode, const BGSCombinedCellGeometryDB::CDXInfoKey& arEntry, uint32_t auiPos, uint32_t auiLevel, BSIntToType<1>);
    void NewRoot(const BGSCombinedCellGeometryDB::CDXInfoKey& akeysplit, uint64_t auiPageIndex);

    Pager* pFPol;                 // 0x00
    PagePtr pRoot;                // 0x08
    uint64_t uiRootPageIndex;     // 0x10
    uint32_t uiActive;            // 0x18
    uint32_t uiDepth;             // 0x1c
};
}

namespace BGSCombinedCellGeometryDB {
class CDX {
public:
    class Pager : public BSBTreeFile::MemoryPager {
    };
};
}

// src: reasoned (alias for the PDB class BPTree<CDX::Pager, PGFSEDL<CDXInfoKey, CDXInfoKey, 4096>, 3>)
typedef BSBTreeFile::BPTree<BGSCombinedCellGeometryDB::CDX::Pager, BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey, BGSCombinedCellGeometryDB::CDXInfoKey, 4096>, 3> CDXTree;

// src: PC_PDB_2019 0x140369600
template <>
bool CDXTree::CursorInsertAt(Cursor& arCursor, const BGSCombinedCellGeometryDB::CDXInfoKey& arEntry, BGSCombinedCellGeometryDB::CDXInfoKey& arPrevious, bool abKeyFound)
{
    bool bResult = false;
    if (arCursor.uiDepth == uiDepth) {
        uint32_t uiLevel = arCursor.uiDepth - 1;
        PagePtr pPage = arCursor.PageA[uiLevel].pPage;
        uint32_t uiPos = arCursor.uiPosA[uiLevel];
        if (abKeyFound) {
            arPrevious = pPage.pLN->EntryA[uiPos];
            pPage.pLN->EntryA[uiPos] = arEntry;
            bResult = true;
        } else {
            bResult = TryInsertAt(pPage.pLN, arEntry, uiPos);
            if (!bResult) {
                if (uiLevel) {
                    bResult = CursorBalancedInsert(arCursor, pPage.pLN, arEntry, uiPos, uiLevel - 1, BSIntToType<1>());
                } else {
                    BGSCombinedCellGeometryDB::CDXInfoKey keysplit;
                    uint64_t uinewPage = 0;
                    void* pNewPage = 0;
                    if (pFPol->AllocatePage(pNewPage, uinewPage)) {
                        InsertSplit(static_cast<LeafNode*>(pNewPage), pPage.pLN, arEntry, uiPos, keysplit);
                        NewRoot(keysplit, uinewPage);
                        bResult = true;
                    }
                }
            }
            if (bResult)
                ++uiActive;
        }
    }
    return bResult;
}
}   // namespace f4m_140369600

// @f4 0x140369780
namespace f4m_140369780 {
struct TreeKey {
  unsigned __int64 first, second;
  TreeKey() : first(0), second(0) {}
  TreeKey(const TreeKey &k) : first(k.first), second(k.second) {}
};

struct InteriorPage;
typedef InteriorPage *PageLink;
struct InteriorPage {
  TreeKey keys[170];
  PageLink children[171];
  unsigned pageMetadata;
  unsigned count;
  void shiftRight(unsigned index, unsigned end) {
    unsigned moved = end - index;
    if (moved) {
      unsigned keyBytes = moved * sizeof(TreeKey),
               childBytes = moved * sizeof(PageLink);
      memmove_s(keys + index + 1, keyBytes, keys + index, keyBytes);
      memmove_s(children + index + 2, childBytes, children + index + 1,
                childBytes);
    }
  }
  bool insert(const TreeKey &key, PageLink child, unsigned index) {
    unsigned size = count;
    bool fits = size < 170;
    if (fits) {
      shiftRight(index, size);
      new (keys + index) TreeKey(key);
      children[index + 1] = child;
      count = size + 1;
    }
    return fits;
  }
};
typedef InteriorPage TreePage;

struct PageHandle {
  TreePage *page;
  unsigned __int64 pageIndex;
};
struct TreePath {
  PageHandle nodes[3];
  unsigned slots[3];
  unsigned depth;
};
struct PagePtr {
  TreePage *page;
  operator TreePage *() const { return page; }
  TreePage *operator->() const { return page; }
};
struct ChildIndex {
  unsigned __int64 index;
  operator PageLink() const { return (PageLink)index; }
};
struct PageAllocator;
struct Leaf;
struct LeafRecord;
struct ResourceTree {
  PageAllocator *allocator;
  TreePage *root;
  unsigned __int64 rootIndex;
  unsigned records, height;
};
extern bool FUN_141b59dd0(PageAllocator *, TreePage *&, PageLink &);
extern void FUN_14036b360(TreePage *, Leaf *, const LeafRecord &, unsigned,
                          TreeKey &);
extern bool FUN_140371c60(PageLink, TreePage *, const TreeKey &, PageLink,
                          unsigned, TreePage *, unsigned);
extern bool FUN_1403719a0(PageLink, TreePage *, const TreeKey &, PageLink,
                          unsigned, TreePage *, unsigned);
extern void FUN_14036b4c0(TreePage *, TreePage *, TreeKey &, PageLink,
                          unsigned);
namespace BGSCombinedCellGeometryDB
{
    class CDXInfoKey
    {
    public:
        unsigned __int64 first, second;
        CDXInfoKey() : first(0), second(0) {}
        CDXInfoKey(const CDXInfoKey& k) : first(k.first), second(k.second) {}
    };

    namespace CDX
    {
        class Pager
        {
        public:
            char pad00[8];
        };
    }
}

namespace BSBTreeFile
{
    template <class TKey, class TValue, int N>
    struct PGFSEDL
    {
        struct LeafNode;

        BGSCombinedCellGeometryDB::CDX::Pager* allocator;
        PagePtr root;
        unsigned __int64 rootIndex;
        unsigned records, height;
    };

    template <class TPager, class TTree, int N>
    class BPTree : public TTree
    {
    public:
        struct Cursor
        {
            PageHandle nodes[3];
            unsigned slots[3];
            unsigned depth;
        };

    private:
        bool CursorInsertSplitNonRoot(Cursor& arCursor, typename TTree::LeafNode* apLeaf,
            const BGSCombinedCellGeometryDB::CDXInfoKey& arEntry,
            unsigned int auiLeafPos, unsigned int auiParentIndex);
    };
}

// src: PC_PDB_2019 0x140369780
bool BSBTreeFile::BPTree<BGSCombinedCellGeometryDB::CDX::Pager, BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey, BGSCombinedCellGeometryDB::CDXInfoKey, 4096>, 3>::CursorInsertSplitNonRoot(
    Cursor& arCursor, PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey, BGSCombinedCellGeometryDB::CDXInfoKey, 4096>::LeafNode* apLeaf,
    const BGSCombinedCellGeometryDB::CDXInfoKey& arEntry, unsigned int auiLeafPos, unsigned int auiParentIndex) {
  TTree *self = this;
  PageLink handle = 0;
  TreePage *newPage = 0;
  bool success = FUN_141b59dd0((PageAllocator*)self->allocator, newPage, handle);
  if (success) {
    BGSCombinedCellGeometryDB::CDXInfoKey key;
    unsigned pending = 1;
    unsigned remainingLevels = auiParentIndex + 1;
    PageLink child = handle;
    FUN_14036b360(newPage, (Leaf*)apLeaf, (const LeafRecord&)arEntry, auiLeafPos, (TreeKey&)key);
    do {
      TreePage *page = arCursor.nodes[auiParentIndex].page;
      unsigned index = arCursor.slots[auiParentIndex];
      if (page->insert((const TreeKey&)key, child, index))
        pending = false;
      else {
        if (auiParentIndex) {
          unsigned parentLevel = auiParentIndex - 1;
          TreePage *parent = arCursor.nodes[parentLevel].page;
          unsigned branch = arCursor.slots[parentLevel];
          if (branch + 1 <= parent->count &&
              FUN_140371c60(parent->children[branch + 1], page, (const TreeKey&)key, child,
                            index, parent, branch))
            pending = false;
          if (pending && branch &&
              FUN_1403719a0(parent->children[branch - 1], page, (const TreeKey&)key, child,
                            index, parent, branch))
            pending = false;
        }
        if (pending) {
          TreePage *right = 0;
          if (FUN_141b59dd0((PageAllocator*)self->allocator, right, handle)) {
            FUN_14036b4c0(right, page, (TreeKey&)key, child, index);
            child = handle;
            remainingLevels = auiParentIndex--;
          }
        }
      }
      if (!remainingLevels) {
        if (pending) {
          PageLink left = 0;
          TreePage *copy = 0;
          if (FUN_141b59dd0((PageAllocator*)self->allocator, copy, left)) {
            memcpy_s(copy, sizeof(TreePage), (TreePage*)self->root, sizeof(TreePage));
            PagePtr root = self->root;
            ChildIndex leftChild = { (unsigned __int64)left };
            new (root->keys) TreeKey((const TreeKey&)key);
            root->children[0] = leftChild;
            root->children[1] = child;
            root->count = 1;
            ++self->height;
          }
        }
        return true;
      }
    } while (pending);
    return true;
  }
  return false;
}
}   // namespace f4m_140369780

// @f4 0x140369ab0
namespace f4m_140369ab0 {
namespace BGSCombinedCellGeometryDB {
class CDXInfoKey {
public:
    unsigned __int64 HighBits;
    unsigned __int64 LowBits;
};
class CDX {
public:
    class Pager;
};
}

namespace BSBTreeFile {
template<class Key, int PageSize>
struct PageBasics {
    static const unsigned* QFlagsAddr(const void* page) {
        return static_cast<const unsigned*>(page) + PageSize / sizeof(unsigned) - 1;
    }

    struct InteriorNode {
        Key KeyA[170];
        unsigned __int64 uiPageIndexA[171];
    };

    static const InteriorNode* QInteriorNode(const void* page) {
        return (*QFlagsAddr(page) & 0x80000000) ? 0 : static_cast<const InteriorNode*>(page);
    }
};

template<class Entry, class Key, int PageSize>
struct PGFSEDL : public PageBasics<Key, PageSize> {
    struct LeafNode {
        Entry EntryA[254];
    };

    static bool GetAt(LeafNode* node, unsigned pos, Entry& entry) {
        bool valid = pos < (*PageBasics<Key, PageSize>::QFlagsAddr(node) & 0x7fffffff);
        if (valid)
            entry = node->EntryA[pos];
        return valid;
    }
};

template<class Pager, class Policy, int MaxDepth>
class BPTree : public Policy {
public:
    class PagePtr {
    public:
        operator typename Policy::LeafNode*() const { return pLN; }
        union {
            typename Policy::InteriorNode* pIN;
            typename Policy::LeafNode* pLN;
            void* pV;
        };
    };

    struct Cursor {
        struct PageEntry {
            PagePtr pPage;
            unsigned __int64 uiPageIndex;
        };
        PageEntry PageA[MaxDepth];
        unsigned uiPosA[MaxDepth];
        unsigned uiDepth;
    };

    bool CursorGetAt(const Cursor& cursor, BGSCombinedCellGeometryDB::CDXInfoKey& entry) const {
        return cursor.uiDepth == uiDepth &&
               Policy::GetAt(cursor.PageA[uiDepth - 1].pPage, cursor.uiPosA[uiDepth - 1], entry);
    }

    bool CursorNext(Cursor& arCursor, BGSCombinedCellGeometryDB::CDXInfoKey& arEntry) const;

    Pager* pFPol;
    PagePtr pRoot;
    unsigned __int64 uiRootPageIndex;
    unsigned uiActive;
    unsigned uiDepth;
};

typedef BGSCombinedCellGeometryDB::CDXInfoKey Key;
typedef PGFSEDL<Key, Key, 4096> Policy;
typedef BPTree<BGSCombinedCellGeometryDB::CDX::Pager, Policy, 3> Tree;

// src: PC_PDB_2019 0x140369ab0
template<> bool Tree::CursorNext(Cursor& arCursor, Key& arEntry) const
{
    bool found = GetAt(arCursor.PageA[uiDepth - 1].pPage, arCursor.uiPosA[uiDepth - 1], arEntry);

    if (found) {
        ++arCursor.uiPosA[arCursor.uiDepth - 1];
    } else if (uiDepth > 1) {
        unsigned level = arCursor.uiDepth - 2;
        for (;;) {
            unsigned next = arCursor.uiPosA[level] + 1;
            PagePtr page = arCursor.PageA[level].pPage;
            if (next <= *QFlagsAddr(arCursor.PageA[level].pPage.pIN)) {
                const Policy::InteriorNode* node = QInteriorNode(page.pV);
                do {
                    arCursor.uiPosA[level++] = next;
                    page.pV = reinterpret_cast<void*>(node->uiPageIndexA[next]);
                    arCursor.PageA[level].pPage = page;
                    arCursor.PageA[level].uiPageIndex = node->uiPageIndexA[next];
                    node = QInteriorNode(page.pV);
                    next = 0;
                } while (node);

                arCursor.uiPosA[level] = 0;
                found = CursorGetAt(arCursor, arEntry);
                ++arCursor.uiPosA[level];
                if (found)
                    break;
            } else if (level) {
                --level;
                continue;
            } else {
                break;
            }
        }
    }
    return found;
}
}
}   // namespace f4m_140369ab0

// @f4 0x140369c60
namespace f4m_140369c60 {
namespace BGSCombinedCellGeometryDB
{
    class CDXInfoKey
    {
    public:
        uint64_t first;
        uint64_t second;
    };
    namespace CDX
    {
        class Pager;
    }
}

namespace BSBTreeFile
{
    template <class TKey, unsigned int PAGE_SIZE>
    struct PageBasics
    {
        struct InteriorNode
        {
            TKey KeyA[170];
            void* ChildA[171];
            uint32_t uiReserved;
            uint32_t uiKeyCount;
        };
    };

    template <class TEntry, class TKey, unsigned int PAGE_SIZE>
    struct PGFSEDL
    {
        typedef typename PageBasics<TKey, PAGE_SIZE>::InteriorNode InteriorNode;

        struct LeafNode;

        static bool BalancedInsert(
            LeafNode* __restrict apLeft,
            LeafNode* __restrict apRight,
            LeafNode* __restrict apLeaf,
            const TEntry& arEntry,
            unsigned int auiLeafPos,
            InteriorNode* __restrict apParent,
            unsigned int auiParentPos,
            unsigned int& aruiDirtyMask);
    };

    template <class TPager, class TPageLayout, unsigned int MAX_DEPTH>
    class BPTree : public TPageLayout
    {
    public:
        typedef typename TPageLayout::LeafNode LeafNode;
        typedef typename TPageLayout::InteriorNode InteriorNode;

        struct PagePtr
        {
            PagePtr() : pPage(0) {}
            PagePtr(void* apPage) : pPage(apPage) {}
            void* pPage;
        };

        struct Cursor
        {
            struct PageEntry
            {
                InteriorNode* pPage;
                uint64_t uiPageIndex;
            };

            PageEntry PageA[MAX_DEPTH];
            unsigned int uiPosA[MAX_DEPTH];
            unsigned int uiDepth;
        };

    private:
        bool CursorTrySiblingOverflow(
            const Cursor& arCursor,
            LeafNode* apLeaf,
            const BGSCombinedCellGeometryDB::CDXInfoKey& arEntry,
            unsigned int auiLeafPos,
            unsigned int auiParentIndex) const;

        TPager* pFPol;
        PagePtr pRoot;
        uint64_t uiRootPageIndex;
        unsigned int uiActive;
        unsigned int uiDepth;
    };
}

// src: PC_PDB_2019 0x140369c60
template <>
bool BSBTreeFile::BPTree<
    BGSCombinedCellGeometryDB::CDX::Pager,
    BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey, BGSCombinedCellGeometryDB::CDXInfoKey, 4096>,
    3>::CursorTrySiblingOverflow(
    const Cursor& arCursor,
    LeafNode* apLeaf,
    const BGSCombinedCellGeometryDB::CDXInfoKey& arEntry,
    unsigned int auiLeafPos,
    unsigned int auiParentIndex) const
{
    InteriorNode* pParent = arCursor.PageA[auiParentIndex].pPage;
    PagePtr kLeft;
    PagePtr kRight;
    unsigned int uiParentPos = arCursor.uiPosA[auiParentIndex];

    unsigned int uiSiblings = (uiParentPos != 0)
        ? (kLeft.pPage = pParent->ChildA[uiParentPos - 1], true)
        : false;
    uiSiblings += (uiParentPos + 1 <= pParent->uiKeyCount)
        ? (kRight.pPage = pParent->ChildA[uiParentPos + 1], true)
        : false;
    if (uiSiblings != 0)
    {
        unsigned int uidirtyMask;
        return BalancedInsert(
            static_cast<LeafNode*>(kLeft.pPage),
            static_cast<LeafNode*>(kRight.pPage),
            apLeaf,
            arEntry,
            auiLeafPos,
            pParent,
            uiParentPos,
            uidirtyMask);
    }

    return false;
}
}   // namespace f4m_140369c60

// @f4 0x140369d10
namespace f4m_140369d10 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140369d10(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140369d10

// @f4 0x140369d50
namespace f4m_140369d50 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140369d50(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140369d50

// @f4 0x140369da0
namespace f4m_140369da0 {
void FUN_141b138c0(void);

void FUN_140369da0(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        FUN_141b138c0();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apArg2 + 0x68)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apArg2;
    }
}
}   // namespace f4m_140369da0

// @f4 0x140369e50
namespace f4m_140369e50 {
extern "C" unsigned __int64 DAT_1458d08a8;

extern "C" void FUN_1400f04e0(void* bucket, void* entry);  // EntryQueue::Push  // src: PDB 1.10.155
extern "C" void FUN_141b41e60(void* string);               // BSFixedString::~BSFixedString  // src: PDB 1.10.155
extern "C" bool FUN_141b6e100(void* entry);                // ReleaseEntryAction  // src: PDB 1.10.155

// A handle kept in the queued resource collection.  // src: PDB 1.10.155
struct ResourceHandle
{
    void* pExternal;  // +0x00
    void* name;       // +0x08  (BSFixedString)
    void* unk;        // +0x10
};

// Storage of a BSTArray with a small inline buffer.  // src: PDB 1.10.155
struct SmallArrayStorage
{
    uint32_t uiCapacity : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union
    {
        void* pExternal;
        char internalBuffer[48];
    } Buffer;
};

// One bucket of the release queue.  // src: PDB 1.10.155
struct ReleaseBucket
{
    void* first;
    char pad[16];
};

// Singleton database that owns the release queue.  // src: PDB 1.10.155
struct EntryDb
{
    char pad[0x90700];
    ReleaseBucket releaseQueue[4];  // +0x90700
    volatile uint32_t uiStep;       // +0x90760
};

// BSTArray<BSQueuedResourceCollection<...>::HandleEntry, BSTSmallArrayHeapAllocator<48> >::DestructItems
// src: PDB 1.10.155
void FUN_140369e50(SmallArrayStorage* pArray, unsigned int aiStartIndex, unsigned int aiCount)
{
    void* pStorage = pArray->uiUsingInternalBuffer ? (void*)&pArray->Buffer : (void*)pArray->Buffer.pExternal;
    ResourceHandle* pItems = (ResourceHandle*)pStorage;

    ResourceHandle* pItem = pItems + aiStartIndex;
    if (aiCount != 0)
    {
        unsigned __int64 remaining = aiCount;
        do
        {
            FUN_141b41e60(&pItem->name);
            void* pExternal = pItem->pExternal;
            if (pExternal != nullptr)
            {
                EntryDb* pDb = (EntryDb*)DAT_1458d08a8;
                if (FUN_141b6e100(pExternal))
                {
                    unsigned int uiIndex = pDb->uiStep + 3;
                    uiIndex &= 3;
                    FUN_1400f04e0(&pDb->releaseQueue[uiIndex], pExternal);
                }
            }
            ++pItem;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_140369e50

// @f4 0x140369ef0
namespace f4m_140369ef0 {
void FUN_1403684f0(void*, bool);

void FUN_140369ef0(void* apArg1)
{
    FUN_1403684f0((uint8_t*)apArg1 + 0x88, true);
}
}   // namespace f4m_140369ef0
