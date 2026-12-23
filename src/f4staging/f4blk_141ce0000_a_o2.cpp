// src/f4staging/f4blk_141ce0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141cea0b0
namespace f4m_141cea0b0 {
bool FUN_141ceb280(uint64_t object, uint64_t source, uint64_t value, uint64_t context, uint32_t count, uint32_t flags);
void FUN_141cea7a0(uint64_t object, uint64_t source, uint64_t value, uint64_t context, uint32_t count, uint32_t flags);

void FUN_141cea0b0(uint64_t object, uint64_t source, uint64_t value, uint64_t context, uint32_t count, uint32_t flags)
{
    if (!FUN_141ceb280(object, source, value, context, count, flags))
        FUN_141cea7a0(object, source, value, context, count, flags);
}
}   // namespace f4m_141cea0b0

// @f4 0x141cea130
namespace f4m_141cea130 {
bool FUN_141ceb330(uint64_t object, uint64_t source, uint64_t value, uint64_t context, uint32_t count, uint32_t flags);
void FUN_141ceaae0(uint64_t object, uint64_t source, uint64_t value, uint64_t context, uint32_t count, uint32_t flags);

void FUN_141cea130(uint64_t object, uint64_t source, uint64_t value, uint64_t context, uint32_t count, uint32_t flags)
{
    if (!FUN_141ceb330(object, source, value, context, count, flags))
        FUN_141ceaae0(object, source, value, context, count, flags);
}
}   // namespace f4m_141cea130

// @f4 0x141cea1b0
namespace f4m_141cea1b0 {
struct Element_141cea1b0
{
    uint32_t a;             // 0x00
    uint32_t b;             // 0x04
    uint32_t c;             // 0x08
    uint32_t d;             // 0x0c
    uint64_t e;             // 0x10
};

struct Page_141cea1b0
{
    Element_141cea1b0 items[85];    // 0x000 (24 bytes each)
    char pad7f8[4];
    uint32_t countAndFlags;         // 0x7fc

    uint32_t Count() const { return countAndFlags & 0x7fffffff; }
    bool GetAt(uint32_t index, Element_141cea1b0* out) const
    {
        bool result = index < Count();
        if (result)
        {
            const Element_141cea1b0& src = items[index];
            out->a = src.a;
            out->b = src.b;
            out->c = src.c;
            out->d = src.d;
            out->e = src.e;
        }
        return result;
    }
};

struct PageSlot_141cea1b0
{
    Page_141cea1b0* page;
    void* pad;
};

struct Stack_141cea1b0
{
    PageSlot_141cea1b0 slots[7];    // 0x00
    uint32_t indices[7];            // 0x70
    uint32_t depth;                 // 0x8c
};

struct Cursor_141cea1b0
{
    char pad00[0x1c];
    uint32_t depth;                 // 0x1c

    bool FUN_141cea1b0(Stack_141cea1b0* stack, Element_141cea1b0* out);
};

// BSBTreeFile::BPTree<...MasterTextureDB...,7>::CursorGetAt (PC_PDB_2019 0x141cea1b0): this = tree, stack = Cursor
bool Cursor_141cea1b0::FUN_141cea1b0(Stack_141cea1b0* stack, Element_141cea1b0* out)
{
    uint32_t level = depth;
    if (stack->depth != level)
        return false;
    uint32_t last = level - 1;
    Page_141cea1b0* page = stack->slots[last].page;
    uint32_t index = stack->indices[last];
    if (page->GetAt(index, out))
        return true;
    return false;
}
}   // namespace f4m_141cea1b0

// @f4 0x141cea220
namespace f4m_141cea220 {
struct EntryKey {
    __forceinline EntryKey& operator=(const EntryKey& other) {
        type = other.type;
        uint64_t id = other.Id();
        low = static_cast<uint32_t>(id);
        high = static_cast<uint32_t>(id >> 32);
        return *this;
    }

    __forceinline uint64_t Id() const {
        return (static_cast<uint64_t>(high) << 32) | low;
    }

    uint32_t low;
    uint32_t high;
    uint32_t type;
};

struct TreeEntry {
    EntryKey key;
    uint32_t value;
};

struct TreeNode {
    TreeEntry entries[0x7f];
    uint8_t unk7f0[0xc];
    uint32_t count;
};

struct TreeCursor {
    struct Level {
        TreeNode* node;
        uint64_t unk08;
    };

    Level levels[7];
    uint32_t indices[7];
    uint32_t depth;
};

struct EntryTree {
    bool FUN_141cea220(TreeCursor* cursor, TreeEntry* out);

    uint8_t unk00[0x1c];
    uint32_t height;
};

// Copies the entry under the cursor when the cursor is at a valid leaf position.
bool EntryTree::FUN_141cea220(TreeCursor* cursor, TreeEntry* out) {
    uint32_t levels = height;
    if (cursor->depth == levels) {
        uint32_t level = levels - 1;
        TreeNode* node = cursor->levels[level].node;
        uint32_t index = cursor->indices[level];
        bool valid = index < (node->count & 0x7fffffff);
        if (valid) {
            *out = node->entries[index];
            return true;
        }
        return valid;
    }
    return false;
}
}   // namespace f4m_141cea220

// @f4 0x141cea290
namespace f4m_141cea290 {
struct ResourceId
{
    uint32_t name;
    uint32_t extension;
    uint32_t directory;
};

struct ResourceNode
{
    ResourceNode* const& Child(uint32_t index) const
    {
        const size_t childrenOffset = 0x540;
        const char* bytes = reinterpret_cast<const char*>(this);
        return reinterpret_cast<ResourceNode* const*>(bytes + childrenOffset)[index];
    }

    ResourceNode* Branch()
    {
        const size_t flagsOffset = 0x7fc;
        const uint32_t leafFlag = 0x80000000;
        const char* bytes = reinterpret_cast<const char*>(this);
        return (*reinterpret_cast<const uint32_t*>(bytes + flagsOffset) & leafFlag) ? 0 : this;
    }
};

uint32_t FUN_141ced970(ResourceNode* node, const ResourceId& id);
bool FUN_141cedfe0(ResourceNode* node, const ResourceId& id, uint32_t* index);

struct NodeCursor
{
    ResourceNode* node;
    ResourceNode* cached;
};

struct ResourcePath
{
    NodeCursor levels[7];
    uint32_t indices[7];
    uint32_t depth;
};

struct ResourceTree
{
    void* storage;
    NodeCursor root;
    uint32_t entryCount;
    uint32_t height;

    bool FUN_141cea290(ResourcePath& path, const ResourceId& id);
};

bool ResourceTree::FUN_141cea290(ResourcePath& path, const ResourceId& id)
{
    bool found = false;
    uint32_t depth = 0;
    if (path.levels[0].node != root.node)
    {
        path.levels[0].node = root.node;
        path.levels[0].cached = root.cached;
    }

    do
    {
        const uint32_t level = depth;
        ResourceNode* node = path.levels[level].node;
        ResourceNode* branch = node->Branch();
        if (branch)
        {
            const uint32_t index = FUN_141ced970(branch, id);
            ++depth;
            path.indices[level] = index;
            ResourceNode* const& child = branch->Child(index);
            if (path.levels[depth].cached != child)
            {
                path.levels[depth].node = child;
                path.levels[depth].cached = child;
            }
        }
        else
        {
            found = FUN_141cedfe0(node, id, &path.indices[level]);
            ++depth;
        }
    } while (depth < height);

    path.depth = depth;
    return found;
}
}   // namespace f4m_141cea290

// @f4 0x141cea370
namespace f4m_141cea370 {
struct ResourceId
{
    uint32_t name;
    uint32_t extension;
    uint32_t directory;
};

struct ResourceNode
{
    ResourceNode* const& Child(uint32_t index) const
    {
        const size_t childrenOffset = 0x4b0;
        const char* bytes = reinterpret_cast<const char*>(this);
        return reinterpret_cast<ResourceNode* const*>(bytes + childrenOffset)[index];
    }

    ResourceNode* Branch()
    {
        const size_t flagsOffset = 0x7fc;
        const uint32_t leafFlag = 0x80000000;
        const char* bytes = reinterpret_cast<const char*>(this);
        return (*reinterpret_cast<const uint32_t*>(bytes + flagsOffset) & leafFlag) ? 0 : this;
    }
};

uint32_t FUN_141ced8b0(ResourceNode* node, const ResourceId& id);
bool FUN_141cee100(ResourceNode* node, const ResourceId& id, uint32_t* index);

struct NodeCursor
{
    ResourceNode* node;
    ResourceNode* cached;
};

struct ResourcePath
{
    NodeCursor levels[7];
    uint32_t indices[7];
    uint32_t depth;
};

struct ResourceTree
{
    void* storage;
    NodeCursor root;
    uint32_t entryCount;
    uint32_t height;

    bool FUN_141cea370(ResourcePath& path, const ResourceId& id);
};

bool ResourceTree::FUN_141cea370(ResourcePath& path, const ResourceId& id)
{
    bool found = false;
    uint32_t depth = 0;
    if (path.levels[0].node != root.node)
    {
        path.levels[0].node = root.node;
        path.levels[0].cached = root.cached;
    }

    do
    {
        const uint32_t level = depth;
        ResourceNode* node = path.levels[level].node;
        ResourceNode* branch = node->Branch();
        if (branch)
        {
            const uint32_t index = FUN_141ced8b0(branch, id);
            ++depth;
            path.indices[level] = index;
            ResourceNode* const& child = branch->Child(index);
            if (path.levels[depth].cached != child)
            {
                path.levels[depth].node = child;
                path.levels[depth].cached = child;
            }
        }
        else
        {
            found = FUN_141cee100(node, id, &path.indices[level]);
            ++depth;
        }
    } while (depth < height);

    path.depth = depth;
    return found;
}
}   // namespace f4m_141cea370

// @f4 0x141cea450
namespace f4m_141cea450 {
// Source: disassembly of 0x141cea450 + library pdb_class (BPTree, Cursor, PageEntry, PagePtr, MasterTextureDB::Entry, Info, PGFSEDL, LeafNode, PagerType, MemoryPager), library brief locals (uinewPage, keysplit), pack callee names.

// Layouts: PC_PDB_2019 class facts (credit mathisto), bssystem/bstbtreefile.h and BSTextureArray.

template <int N> struct BSIntToType {};

namespace BSTextureArray {
    struct Info {
        unsigned int uiWidth;    // 0x0
        unsigned int uiHeight;   // 0x4
        unsigned int uiFormat;   // 0x8
        unsigned int uiUserKey;  // 0xc
    };
    class MasterTexture;
    namespace MasterTextureDB {
        struct Entry {
            ~Entry();
            Entry& operator=(const Entry& arEntry) { Key = arEntry.Key; pValue = arEntry.pValue; return *this; }
            Info Key;                 // 0x00
            MasterTexture* pValue;    // 0x10
        };
    }
}

namespace BSBTreeFile {
    class MemoryPager {
    public:
        bool AllocatePage(void*& arpPage, unsigned __int64& aruiPage);
        unsigned int uiPageSize;   // 0x0
    };

    template <class K, unsigned int SIZE>
    struct PageBasics {
        struct InteriorNode;
    };

    template <class E, class K, unsigned int SIZE>
    struct PGFSEDL : public PageBasics<K, SIZE> {
        struct LeafNode {
            E EntryA[(SIZE - 32) / sizeof(E)];   // 2016 bytes for the 24-byte entry
        };
        static bool TryInsertAt(LeafNode* apNode, const E& arEntry, unsigned int auiPos);
        static void InsertSplit(LeafNode* __restrict apNew, LeafNode* __restrict apOld, const E& arEntry, unsigned int auiPos, K& arSplit);
    };
}

namespace BSTextureArray {
    class PagerType : public BSBTreeFile::MemoryPager {};
}

namespace BSBTreeFile {
    template <class P, class F, unsigned int DEPTH>
    class BPTree;

    // src: reasoned (alias for the PDB leaf policy PGFSEDL<MasterTextureDB::Entry, Info, 2048> of this tree)
    typedef PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048> MasterTextureLeaves;

    template <>
    class BPTree<BSTextureArray::PagerType, MasterTextureLeaves, 7> : public MasterTextureLeaves {
    public:
        // src: reasoned (alias for the PDB entry type BSTextureArray::MasterTextureDB::Entry)
        typedef BSTextureArray::MasterTextureDB::Entry Entry;
        // src: reasoned (alias for the PDB key type BSTextureArray::Info)
        typedef BSTextureArray::Info Key;
        class PagePtr {
        public:
            union {
                PageBasics<Key, 2048>::InteriorNode* pIN;
                LeafNode* pLN;
                void* pV;
            };
        };
        struct Cursor {
            struct PageEntry {
                PagePtr pPage;                  // 0x0
                unsigned __int64 uiPageIndex;   // 0x8
            };
            PageEntry PageA[7];        // 0x00
            unsigned int uiPosA[7];    // 0x70
            unsigned int uiDepth;      // 0x8c
        };

        bool CursorInsertAt(Cursor& arCursor, const Entry& arEntry, Entry& arPrevious, bool abKeyFound);

        BSTextureArray::PagerType* pFPol;   // 0x00
        PagePtr pRoot;                      // 0x08
        unsigned __int64 uiRootPageIndex;   // 0x10
        unsigned int uiActive;              // 0x18
        unsigned int uiDepth;               // 0x1c

    private:
        bool CursorBalancedInsert(Cursor& arCursor, LeafNode* apNode, const Entry& arEntry, unsigned int auiPos, unsigned int auiLevel, BSIntToType<1>);
        void NewRoot(const Key& arKey, unsigned __int64 auiPage);
    };

    // src: reasoned (alias for the PDB class BPTree<PagerType, PGFSEDL<MasterTextureDB::Entry, Info, 2048>, 7>)
    typedef BPTree<BSTextureArray::PagerType, MasterTextureLeaves, 7> MasterTextureTree;

    // src: PC_PDB_2019 0x141cea450
    bool MasterTextureTree::CursorInsertAt(Cursor& arCursor, const Entry& arEntry, Entry& arPrevious, bool abKeyFound)
    {
        bool bResult = false;
        if (arCursor.uiDepth == uiDepth) {
            unsigned int uiLevel = arCursor.uiDepth - 1;
            PagePtr pPage = arCursor.PageA[uiLevel].pPage;
            unsigned int uiPos = arCursor.uiPosA[uiLevel];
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
                        unsigned __int64 uinewPage = 0;
                        void* pnewPage = 0;
                        if (pFPol->AllocatePage(pnewPage, uinewPage)) {
                            Key keysplit;
                            InsertSplit(static_cast<LeafNode*>(pnewPage), pPage.pLN, arEntry, uiPos, keysplit);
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
}
}   // namespace f4m_141cea450

// @f4 0x141cea5f0
namespace f4m_141cea5f0 {
// bscoretypes.h
template <int N>
struct BSIntToType
{
};

namespace BSResource
{
// src: reasoned layout (file and extension hashes, then the directory hash: the 12-byte ID before
// IDToVirtualEntry::uiVirtualIndex at 0xc). The game copies the file/extension pair as one 64-bit key
// (two dword loads combined with shl/or, then split stores), and the directory first.
struct FileID
{
    uint64_t QKey() const { return (static_cast<uint64_t>(uiExt) << 32) | uiFile; }
    void SetKey(uint64_t auiKey) { uiFile = static_cast<unsigned int>(auiKey); uiExt = static_cast<unsigned int>(auiKey >> 32); }
    unsigned int uiFile;   // 0x00
    unsigned int uiExt;    // 0x04
};
struct ID : public FileID
{
    ID() { uiFile = 0; uiExt = 0; uiDir = 0; }
    ID& operator=(const ID& aRHS) { uiDir = aRHS.uiDir; SetKey(aRHS.QKey()); return *this; }
    unsigned int uiDir;   // 0x08
};
}  // namespace BSResource

namespace BSBTreeFile
{
class MemoryPager
{
public:
    bool AllocatePage(void*& apPage, uint64_t& auiPageIndex);

    uint32_t uiPageSize;   // 0x00
};

template <class Key, unsigned int PageSize>
struct PageBasics
{
    struct InteriorNode;
};

template <class Value, class Key, unsigned int PageSize>
struct PGFSEDL : public PageBasics<Key, PageSize>
{
    typedef Value ValueType;
    typedef Key KeyType;

    struct LeafNode
    {
        Value EntryA[PageSize / sizeof(Value) - 1];
    };

    static bool TryInsertAt(LeafNode* apNode, const Value& arEntry, unsigned int auiPos);
    static void InsertSplit(LeafNode* __restrict apNewNode, LeafNode* __restrict apNode, const Value& arEntry, unsigned int auiPos,
                            Key& akeysplit);
};

template <class Pager, class Policy, unsigned int Depth>
class BPTree : public Policy
{
public:
    class PagePtr
    {
    public:
        union
        {
            typename Policy::InteriorNode* pIN;
            typename Policy::LeafNode* pLN;
            void* pV;
        };
    };

    struct Cursor
    {
        struct PageEntry
        {
            PagePtr pPage;          // 0x00
            uint64_t uiPageIndex;   // 0x08
        };

        PageEntry PageA[Depth];   // 0x00
        uint32_t uiPosA[Depth];   // 0x70
        uint32_t uiDepth;         // 0x8c
    };

    typedef typename Policy::ValueType Value;
    typedef typename Policy::KeyType Key;

    bool CursorInsertAt(Cursor& arCursor, const Value& arEntry, Value& arPrevious, bool abKeyFound);

private:
    bool CursorBalancedInsert(Cursor& arCursor, typename Policy::LeafNode* apNode, const Value& arEntry, unsigned int auiPos,
                              unsigned int auiLevel, BSIntToType<1>);
    void NewRoot(const Key& akeysplit, uint64_t auiPageIndex);

    Pager* pFPol;               // 0x00
    PagePtr pRoot;              // 0x08
    uint64_t uiRootPageIndex;   // 0x10
    uint32_t uiActive;          // 0x18
    uint32_t uiDepth;           // 0x1c
};
}  // namespace BSBTreeFile

namespace BSTextureArray
{
class PagerType : public BSBTreeFile::MemoryPager
{
};

class MasterTexture
{
public:
    struct IDToVirtualEntry
    {
        BSResource::ID ID;           // 0x00
        unsigned int uiVirtualIndex;   // 0x0c
    };
};
}  // namespace BSTextureArray

typedef BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048> TexturePolicy;
typedef BSBTreeFile::BPTree<BSTextureArray::PagerType, TexturePolicy, 7> TextureTree;
typedef BSTextureArray::MasterTexture::IDToVirtualEntry TextureEntry;

// src: PC_PDB_2019 0x141cea5f0
template <>
bool TextureTree::CursorInsertAt(Cursor& arCursor, const TextureEntry& arEntry, TextureEntry& arPrevious, bool abKeyFound)
{
    bool bResult = false;
    if (arCursor.uiDepth == uiDepth)
    {
        unsigned int uiLevel = arCursor.uiDepth - 1;
        PagePtr pPage = arCursor.PageA[uiLevel].pPage;
        unsigned int uiPos = arCursor.uiPosA[uiLevel];
        if (abKeyFound)
        {
            arPrevious = pPage.pLN->EntryA[uiPos];
            pPage.pLN->EntryA[uiPos] = arEntry;
            bResult = true;
        }
        else
        {
            bResult = TryInsertAt(pPage.pLN, arEntry, uiPos);
            if (!bResult)
            {
                if (uiLevel)
                {
                    bResult = CursorBalancedInsert(arCursor, pPage.pLN, arEntry, uiPos, uiLevel - 1, BSIntToType<1>());
                }
                else
                {
                    BSResource::ID keysplit;
                    uint64_t uinewPage = 0;
                    void* pNewPage = 0;
                    if (pFPol->AllocatePage(pNewPage, uinewPage))
                    {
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
}   // namespace f4m_141cea5f0

// @f4 0x141cea7a0
namespace f4m_141cea7a0 {
// src: PC_PDB_2019 0x141cea7a0
namespace BSTextureArray
{
class PagerType;

struct Info
{
    // src: sibling texture tree
    unsigned int uiWidth;
    unsigned int uiHeight;
    unsigned int uiFormat;
    unsigned int uiUserKey;
};

struct MasterTexture;

namespace MasterTextureDB
{
struct Entry
{
    Info Key;
    MasterTexture* pValue;
};
}
}

namespace BSBTreeFile
{
// src: PC_PDB_2019 0x141b59dd0
class MemoryPager
{
public:
    bool AllocatePage(void*& page, uint64_t& pageIndex);
};

template <class Key, unsigned int PageSize>
struct PageBasics
{
    enum { InteriorCapacity = (PageSize - sizeof(uint64_t) - sizeof(unsigned int)) /
                              (sizeof(Key) + sizeof(uint64_t)) };

    struct InteriorNode
    {
        // src: reasoned names from separator keys, child page references and the page trailer
        Key KeyA[InteriorCapacity];
        uint64_t ChildA[InteriorCapacity + 1];
        uint64_t reservedLink;
        uint64_t reservedIndex;
        unsigned int pageFlags;
        unsigned int uiCount;
    };

    // src: PC_PDB_2019 0x141cee610
    static void ShiftRight(InteriorNode* page, unsigned int position, unsigned int count)
    {
        const unsigned int moveCount = count - position;
        if (moveCount)
        {
            const unsigned int keyBytes = moveCount * sizeof(Key);
            const unsigned int childBytes = moveCount * sizeof(uint64_t);
            memmove_s(&page->KeyA[position] + 1, keyBytes, &page->KeyA[position], keyBytes);
            memmove_s(&page->ChildA[position + size_t(2)], childBytes,
                      &page->ChildA[position + size_t(1)], childBytes);
        }
    }

    // src: PC_PDB_2019 0x141cee880
    static bool TryInsertAt(InteriorNode* page, const Key& key, uint64_t childPage,
                            unsigned int position)
    {
        const unsigned int count = page->uiCount;
        const bool hasRoom = count < InteriorCapacity;
        if (hasRoom)
        {
            ShiftRight(page, position, count);
            new (&page->KeyA[position]) Key(key);
            page->ChildA[position + 1] = childPage;
            page->uiCount = count + 1;
        }
        return hasRoom;
    }

    // src: PC_PDB_2019 0x141cecd10
    static void InsertSplit(InteriorNode* __restrict newPage, InteriorNode* __restrict page, Key& separator,
                            uint64_t childPage, unsigned int position);
    // src: PC_PDB_2019 0x141ceec00
    static bool TryOverflowLeft(InteriorNode* __restrict left, InteriorNode* __restrict page, const Key& separator,
                                uint64_t childPage, unsigned int position, InteriorNode* __restrict parent,
                                unsigned int parentPosition);
    // src: PC_PDB_2019 0x141cef130
    static bool TryOverflowRight(InteriorNode* __restrict right, InteriorNode* __restrict page, const Key& separator,
                                 uint64_t childPage, unsigned int position, InteriorNode* __restrict parent,
                                 unsigned int parentPosition);
};

template <class Entry, class Key, unsigned int PageSize>
struct PGFSEDL : PageBasics<Key, PageSize>
{
    struct LeafNode
    {
        Entry EntryA[(PageSize - 32) / sizeof(Entry)];
    };

    // src: PC_PDB_2019 0x141cec810
    static void InsertSplit(LeafNode* __restrict newPage, LeafNode* __restrict page, const Entry& entry,
                            unsigned int position, Key& separator);
};

template <class Pager, class PageFormat, unsigned int MaxDepth>
class BPTree : public PageFormat
{
    typedef typename PageFormat::InteriorNode InteriorNode;
    typedef typename PageFormat::LeafNode LeafNode;

    // src: sibling texture tree
    class PagePtr
    {
    public:
        union
        {
            InteriorNode* pIN;
            LeafNode* pLN;
            void* pV;
        };
    };

    // src: sibling texture tree
    struct ChildIndex
    {
        uint64_t index;

        operator uint64_t() const { return index; }
    };

    Pager* pFPol;
    PagePtr pRoot;
    uint64_t uiRootPageIndex;
    unsigned int uiActive;
    unsigned int uiDepth;

public:
    struct Cursor
    {
        struct PageEntry
        {
            PagePtr pPage;
            uint64_t uiPageIndex;
        };

        PageEntry PageA[MaxDepth];
        unsigned int uiPosA[MaxDepth];
        unsigned int uiDepth;
    };

private:
    // src: PC_PDB_2019 0x141ced4e0
    void NewRoot(const BSTextureArray::Info& key, uint64_t childPage)
    {
        uint64_t previousRootIndex = 0;
        PagePtr previousRoot;
        previousRoot.pV = 0;
        if (pFPol->AllocatePage(previousRoot.pV, previousRootIndex))
        {
            memcpy_s(previousRoot.pV, sizeof(InteriorNode), pRoot.pV, sizeof(InteriorNode));
            const PagePtr root = pRoot;
            // Q14: Keep the old root's page index in a local before constructing the separator.
            const ChildIndex previousRootPage = { previousRootIndex };
            new (root.pIN->KeyA) BSTextureArray::Info(key);
            root.pIN->ChildA[0] = previousRootPage;
            root.pIN->ChildA[1] = childPage;
            root.pIN->uiCount = 1;
            ++uiDepth;
        }
    }

    bool CursorInsertSplitNonRoot(Cursor& arCursor, LeafNode* apLeaf,
                                 const BSTextureArray::MasterTextureDB::Entry& arEntry,
                                 unsigned int auiLeafPos, unsigned int auiParentIndex);
};
}

namespace BSTextureArray
{
class PagerType : public BSBTreeFile::MemoryPager {};
}

typedef BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>
    TexturePageFormat;
typedef BSBTreeFile::PageBasics<BSTextureArray::Info, 2048> TexturePageBasics;

// src: PC_PDB_2019 0x141cea7a0
template <>
bool BSBTreeFile::BPTree<BSTextureArray::PagerType, TexturePageFormat, 7>::CursorInsertSplitNonRoot(
    Cursor& arCursor, LeafNode* apLeaf, const BSTextureArray::MasterTextureDB::Entry& arEntry,
    unsigned int auiLeafPos, unsigned int auiParentIndex)
{
    uint64_t uinewPage = 0;
    PagePtr newLeaf;
    newLeaf.pV = 0;
    if (pFPol->AllocatePage(newLeaf.pV, uinewPage))
    {
        unsigned int depth = auiParentIndex + 1;
        int splitPending = 1;
        uint64_t splitPage = uinewPage;
        BSTextureArray::Info keysplit;
        TexturePageFormat::InsertSplit(newLeaf.pLN, apLeaf, arEntry, auiLeafPos,
                                       keysplit);

        do
        {
            InteriorNode* page = arCursor.PageA[auiParentIndex].pPage.pIN;
            const unsigned int position = arCursor.uiPosA[auiParentIndex];
            if (TexturePageBasics::TryInsertAt(page, keysplit, splitPage, position))
                splitPending = 0;
            else
            {
                if (auiParentIndex)
                {
                    InteriorNode* parent = arCursor.PageA[auiParentIndex - 1].pPage.pIN;
                    const unsigned int parentPosition = arCursor.uiPosA[auiParentIndex - 1];
                    if (parentPosition + 1 <= parent->uiCount &&
                        TexturePageBasics::TryOverflowRight(
                            reinterpret_cast<InteriorNode*>(parent->ChildA[parentPosition + 1]),
                            page, keysplit, splitPage, position, parent, parentPosition))
                        splitPending = 0;
                    if (splitPending && parentPosition &&
                        TexturePageBasics::TryOverflowLeft(
                            reinterpret_cast<InteriorNode*>(parent->ChildA[parentPosition - 1]),
                            page, keysplit, splitPage, position, parent, parentPosition))
                        splitPending = 0;
                }
                if (splitPending)
                {
                    PagePtr newInterior;
                    newInterior.pV = 0;
                    if (pFPol->AllocatePage(newInterior.pV, uinewPage))
                    {
                        TexturePageBasics::InsertSplit(newInterior.pIN, page,
                                                       keysplit, splitPage, position);
                        splitPage = uinewPage;
                        depth = auiParentIndex;
                        --auiParentIndex;
                    }
                }
            }
            if (!depth)
            {
                if (splitPending)
                    NewRoot(keysplit, splitPage);
                return true;
            }
        } while (splitPending);

        return true;
    }
    return false;
}
}   // namespace f4m_141cea7a0

// @f4 0x141ceaae0
namespace f4m_141ceaae0 {
namespace BSResource {
    // src: PC_PDB_2019, member names describe the three components of a resource key.
    struct ID {
        ID() : uiFile(0), uiExtension(0), uiDirectory(0) {}

        unsigned int uiFile;
        unsigned int uiExtension;
        unsigned int uiDirectory;
    };
}

namespace BSGraphics {
    struct TextureHeader;  // src: PC_PDB_2019
}

namespace BSTextureStreamer {
    template <class Header>
    struct NativeDesc;  // src: PC_PDB_2019
}

namespace BSBTreeFile {
    // src: PC_PDB_2019 0x141b59dd0
    class MemoryPager {
    public:
        bool AllocatePage(void*& apPage, uint64_t& auiPageIndex);
    };

    // src: PC_PDB_2019, node members describe the stored keys, child indices and entry count.
    template <class Key, unsigned int PageSize>
    struct PageBasics {
        enum { InteriorCapacity = 100 };

        struct InteriorNode {
            Key KeyA[InteriorCapacity];
            uint64_t ChildA[InteriorCapacity + 1];
            unsigned int uiPageMetadata[(PageSize - InteriorCapacity * sizeof(Key) - (InteriorCapacity + 1) * sizeof(uint64_t)) / sizeof(unsigned int) - 1];
            unsigned int uiCount;
        };

        // src: Reasoned name for shifting the entries at and after the insertion point.
        static void ShiftForInsert(InteriorNode* apNode, unsigned int auiPos, unsigned int auiCount)
        {
            const unsigned int shift = auiCount - auiPos;
            if (shift != 0) {
                const unsigned int keyBytes = static_cast<unsigned int>(shift * sizeof(Key));
                const unsigned int childBytes = static_cast<unsigned int>(shift * sizeof(uint64_t));
                Key* keys = apNode->KeyA + auiPos;
                memmove_s(keys + 1, keyBytes, keys, keyBytes);
                memmove_s(apNode->ChildA + auiPos + 2, childBytes,
                          apNode->ChildA + auiPos + 1, childBytes);
            }
        }

        // src: Reasoned name for inserting a separator without splitting the node.
        static bool TryInsert(InteriorNode* __restrict apNode, const Key& arKey,
                              uint64_t auiPageIndex, unsigned int auiPos)
        {
            const unsigned int count = apNode->uiCount;
            const bool hasRoom = count < InteriorCapacity;
            if (hasRoom) {
                ShiftForInsert(apNode, auiPos, count);
                struct KeySlot { Key* p; };
                KeySlot destination = { apNode->KeyA + auiPos };
                if (destination.p) {
                    new (destination.p) Key(arKey);
                }
                apNode->ChildA[auiPos + 1] = auiPageIndex;
                apNode->uiCount = count + 1;
            }
            return hasRoom;
        }

        static void InsertSplit(InteriorNode* __restrict apRight, InteriorNode* __restrict apLeft,
                                Key& arKey, uint64_t auiPageIndex, unsigned int auiPos);
        static bool TryOverflowRight(InteriorNode* __restrict apRight, InteriorNode* __restrict apNode,
                                     const Key& arKey, uint64_t auiPageIndex, unsigned int auiPos,
                                     InteriorNode* __restrict apParent, unsigned int auiParentPos);
        static bool TryOverflowLeft(InteriorNode* __restrict apLeft, InteriorNode* __restrict apNode,
                                    const Key& arKey, uint64_t auiPageIndex, unsigned int auiPos,
                                    InteriorNode* __restrict apParent, unsigned int auiParentPos);
    };

    // src: PC_PDB_2019 0x141cb79b0
    template <class Entry, class Key, unsigned int PageSize>
    struct PGFSEDL : PageBasics<Key, PageSize> {
        typedef Entry EntryType;
        typedef Key KeyType;
        typedef PageBasics<Key, PageSize> Basics;
        enum { PageBytes = PageSize };

        struct LeafNode;
        static void InsertSplit(LeafNode* __restrict apRight, LeafNode* __restrict apLeft,
                                const Entry& arEntry, unsigned int auiPos, Key& arKey);
    };
}

namespace BSTextureArray {
    class PagerType : public BSBTreeFile::MemoryPager {};  // src: PC_PDB_2019
    class MasterTexture {
    public:
        // src: PC_PDB_2019 (16 bytes)
        struct IDToVirtualEntry {
            BSResource::ID ID;
            unsigned int uiVirtualIndex;
        };
    };
}

namespace BSBTreeFile {
    // src: PC_PDB_2019 0x141cb5840
    template <class Pager, class PagePolicy, unsigned int MaxDepth>
    class BPTree : public PagePolicy {
        typedef typename PagePolicy::Basics Basics;
        typedef typename Basics::InteriorNode InteriorNode;
        typedef typename PagePolicy::LeafNode LeafNode;
        typedef typename PagePolicy::EntryType Entry;
        typedef typename PagePolicy::KeyType Key;

        union PagePtr {
            void* pPage;
            LeafNode* pLeaf;
            InteriorNode* pInterior;
        };

        struct Cursor {
            struct PageEntry {
                PagePtr pPage;
                uint64_t uiPageIndex;
            };

            PageEntry PageA[MaxDepth];
            unsigned int uiPosA[MaxDepth];
            unsigned int uiDepth;
        };

        bool CursorInsertSplitNonRoot(Cursor& arCursor, LeafNode* apLeaf, const Entry& arEntry,
                                      unsigned int auiLeafPos, unsigned int auiParentIndex);

        // src: PC_PDB_2019 0x141cb80c0
        void NewRoot(const Key& arKey, uint64_t auiPageIndex)
        {
            uint64_t rootCopyIndex = 0;
            void* rootCopy = 0;
            if (pFPol->AllocatePage(rootCopy, rootCopyIndex)) {
                memcpy_s(rootCopy, PagePolicy::PageBytes, pRoot.pPage, PagePolicy::PageBytes);
                struct ChildHandle { uint64_t v; };
                PagePtr root = pRoot;
                ChildHandle oldRootPage = { rootCopyIndex };
                new (root.pInterior->KeyA) Key(arKey);
                root.pInterior->ChildA[0] = oldRootPage.v;
                root.pInterior->ChildA[1] = auiPageIndex;
                root.pInterior->uiCount = 1;
                ++uiDepth;
            }
        }

        Pager* pFPol;
        PagePtr pRoot;
        uint64_t uiRootPageIndex;
        unsigned int uiActive;
        unsigned int uiDepth;
    };

    // src: PC_PDB_2019 0x141cb5840
    template <class Pager, class PagePolicy, unsigned int MaxDepth>
    bool BPTree<Pager, PagePolicy, MaxDepth>::CursorInsertSplitNonRoot(
        Cursor& arCursor, LeafNode* apLeaf, const Entry& arEntry,
        unsigned int auiLeafPos, unsigned int auiParentIndex)
    {
        uint64_t uinewPage = 0;
        void* newLeaf = 0;
        if (pFPol->AllocatePage(newLeaf, uinewPage)) {
            Key keysplit;
            unsigned int level = auiParentIndex + 1;
            unsigned int nodeIndex = auiParentIndex;
            unsigned int pending = 1;
            uint64_t splitPage = uinewPage;
            PagePolicy::InsertSplit(static_cast<LeafNode*>(newLeaf), apLeaf, arEntry, auiLeafPos, keysplit);

            for (;;) {
                InteriorNode* node = arCursor.PageA[nodeIndex].pPage.pInterior;
                const unsigned int pos = arCursor.uiPosA[nodeIndex];
                if (Basics::TryInsert(node, keysplit, splitPage, pos)) {
                    pending = 0;
                } else {
                    if (nodeIndex != 0) {
                        const unsigned int parentIndex = nodeIndex - 1;
                        InteriorNode* parent = arCursor.PageA[parentIndex].pPage.pInterior;
                        const unsigned int parentPos = arCursor.uiPosA[parentIndex];
                        if (parentPos + 1 <= parent->uiCount &&
                            Basics::TryOverflowRight(
                                reinterpret_cast<InteriorNode*>(parent->ChildA[parentPos + 1]),
                                node, keysplit, splitPage, pos, parent, parentPos)) {
                            pending = 0;
                        }
                        if (pending && parentPos != 0 &&
                            Basics::TryOverflowLeft(
                                reinterpret_cast<InteriorNode*>(parent->ChildA[parentPos - 1]),
                                node, keysplit, splitPage, pos, parent, parentPos)) {
                            pending = 0;
                        }
                    }

                    if (pending) {
                        void* newInterior = 0;
                        if (pFPol->AllocatePage(newInterior, uinewPage)) {
                            Basics::InsertSplit(static_cast<InteriorNode*>(newInterior), node, keysplit, splitPage, pos);
                            splitPage = uinewPage;
                            level = nodeIndex;
                            --nodeIndex;
                        }
                    }
                }
                if (level == 0) {
                    break;
                }
                if (pending == 0) {
                    return true;
                }
            }

            if (pending) {
                NewRoot(keysplit, splitPage);
            }
            return true;
        }
        return false;
    }

    typedef PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048> ArrayPagePolicy;

    template bool BPTree<BSTextureArray::PagerType, ArrayPagePolicy, 7>::CursorInsertSplitNonRoot(
        Cursor&, ArrayPagePolicy::LeafNode*, const ArrayPagePolicy::EntryType&,
        unsigned int, unsigned int);
}
}   // namespace f4m_141ceaae0

// @f4 0x141ceae10
namespace f4m_141ceae10 {
// src: PC_PDB_2019 0x141ceae10
// src: PC_PDB_2019 0x140369ab0 (BPTree::CursorNext template shape)

namespace BSTextureArray {
class PagerType;
struct Info {
    unsigned unk00;
    unsigned unk04;
    unsigned unk08;
    unsigned unk0C;
};
namespace MasterTextureDB {
struct Entry {
    unsigned unk00;
    unsigned unk04;
    unsigned unk08;
    unsigned unk0C;
    unsigned __int64 unk10;

    Entry& operator=(const Entry& arOther) {
        unk00 = arOther.unk00;
        unk04 = arOther.unk04;
        unk08 = arOther.unk08;
        unk0C = arOther.unk0C;
        unk10 = arOther.unk10;
        return *this;
    }
};
}
}

namespace BSBTreeFile {
template<class Key, int PageSize>
struct PageBasics {
    static const unsigned* QFlagsAddr(const void* page) {
        return static_cast<const unsigned*>(page) + PageSize / sizeof(unsigned) - 1;
    }

    struct InteriorNode {
        enum { keyCapacity = (PageSize - sizeof(unsigned) - sizeof(unsigned __int64)) / (sizeof(Key) + sizeof(unsigned __int64)) };
        Key KeyA[keyCapacity];
        unsigned __int64 uiPageIndexA[keyCapacity + 1];
    };

    static const InteriorNode* QInteriorNode(const void* page) {
        return (*QFlagsAddr(page) & 0x80000000) ? 0 : static_cast<const InteriorNode*>(page);
    }
};

template<class Entry, class Key, int PageSize>
struct PGFSEDL : public PageBasics<Key, PageSize> {
    struct LeafNode {
        Entry EntryA[(PageSize - sizeof(unsigned)) / sizeof(Entry)];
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

    bool CursorGetAt(const Cursor& cursor, BSTextureArray::MasterTextureDB::Entry& entry) const {
        return cursor.uiDepth == uiDepth &&
               Policy::GetAt(cursor.PageA[uiDepth - 1].pPage, cursor.uiPosA[uiDepth - 1], entry);
    }

    bool CursorNext(Cursor& arCursor, BSTextureArray::MasterTextureDB::Entry& arEntry) const;

    Pager* pFPol;
    PagePtr pRoot;
    unsigned __int64 uiRootPageIndex;
    unsigned uiActive;
    unsigned uiDepth;
};

typedef BSTextureArray::MasterTextureDB::Entry Entry;
typedef BSTextureArray::Info Key;
typedef PGFSEDL<Entry, Key, 2048> Policy;
typedef BPTree<BSTextureArray::PagerType, Policy, 7> Tree;

// src: PC_PDB_2019 0x140369ab0
template<> bool Tree::CursorNext(Cursor& arCursor, Entry& arEntry) const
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
}   // namespace f4m_141ceae10
