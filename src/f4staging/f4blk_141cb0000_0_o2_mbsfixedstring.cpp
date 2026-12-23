// src/f4staging/f4blk_141cb0000_0_o2_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x141cb0790
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_141cb0790 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

namespace BSGraphics {
struct TextureHeader;
}

namespace BSResource {
struct ID;
}

namespace BSTextureStreamer {
template <class Header>
struct NativeDesc;
}

namespace BSBTreeFile {

class MemoryPager {
public:
    void DeallocatePage(void* page);
};

template <class Value, class Key, int PageSize>
struct PGFSEDL;

template <int PageSize>
struct PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, PageSize> {
    struct Record {
        unsigned char descriptor[0x78];
        BSFixedString name;
    };

    enum : unsigned {
        PayloadSize = PageSize - 2 * sizeof(unsigned),
        KeySize = 12,  // The branch stores one resource ID per separator.
        BranchCapacity = (PayloadSize - sizeof(uint64_t)) / (KeySize + sizeof(uint64_t))
    };
};

template <class FilePolicy, class Layout, int MaxDepth>
class BPTree : public Layout {
    typedef typename Layout::Record Record;

    struct Page {
        enum : unsigned {
            LeafFlag = 0x80000000u,
            CountMask = LeafFlag - 1
        };

        union {
            unsigned char records[Layout::PayloadSize];
            struct {
                unsigned char keys[Layout::BranchCapacity][Layout::KeySize];
                uint64_t children[Layout::BranchCapacity + 1];
            } branch;
        } data;
        unsigned pageState;
        unsigned countFlags;

        // Only occupied leaf slots contain live records.
        Record& RecordAt(unsigned index)
        {
            return *reinterpret_cast<Record*>(&data.records[index * sizeof(Record)]);
        }

        Page* AsBranch()
        {
            return (countFlags & LeafFlag) ? nullptr : this;
        }
    };

    typedef Page* PagePtr;
    FilePolicy* pFPol;
    PagePtr pRoot;
    uint64_t uiRootPageIndex;
    unsigned uiActive;
    unsigned uiDepth;

public:
    struct Cursor {
        struct PageEntry {
            PagePtr page;
            uint64_t pageIndex;

            void Assign(const uint64_t& child)
            {
                // This in-memory tree uses page addresses as child indices.
                page = reinterpret_cast<PagePtr>(child);
                pageIndex = child;
            }

            void Release(FilePolicy& pager)
            {
                pager.DeallocatePage(page);
                pageIndex = 0;
                page = nullptr;
            }
        };

        PageEntry PageA[MaxDepth];
        unsigned uiPosA[MaxDepth];
        unsigned uiDepth;
    };

    struct NOOPFunctor {};

    template <class Functor>
    void CursorClearEach(Cursor& arCursor, Functor& arFunctor);
};

}

namespace BSTextureStreamer {

class Pager : public BSBTreeFile::MemoryPager {};

}

typedef BSBTreeFile::PGFSEDL<
    BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>
    NativeTextureTreeLayout;
typedef BSBTreeFile::BPTree<BSTextureStreamer::Pager, NativeTextureTreeLayout, 16>
    NativeTextureTree;

// src: PC_PDB_2019 0x141cb0790
template <>
template <>
void NativeTextureTree::CursorClearEach<NativeTextureTree::NOOPFunctor>(
    Cursor& arCursor, NOOPFunctor& arFunctor)
{
    static_assert(sizeof(NativeTextureTree) == 32, "Texture streamer tree size");
    static_assert(sizeof(Record) == 128, "Texture record size");
    static_assert(sizeof(Page) == 4096, "Texture streamer page size");
    static_assert(sizeof(Cursor) == 328, "Texture streamer cursor size");

    if (uiDepth > 1) {
        unsigned level = 0;
        if (arCursor.PageA[0].page != pRoot) {
            arCursor.PageA[0].page = pRoot;
            arCursor.PageA[0].pageIndex = uiRootPageIndex;
        }

        // Follow the leftmost path, reusing pages already held by the cursor.
        do {
            Cursor::PageEntry& entry = arCursor.PageA[level];
            Page* branch = entry.page->AsBranch();
            if (!branch) {
                arCursor.uiPosA[level] = 0;
                ++level;
                continue;
            }

            arCursor.uiPosA[level] = 0;
            ++level;
            if (arCursor.PageA[level].pageIndex != branch->data.branch.children[0]) {
                arCursor.PageA[level].Assign(branch->data.branch.children[0]);
            }
        } while (level < uiDepth);
        --level;

        bool finished = false;
        while (!finished) {
            Cursor::PageEntry& leaf = arCursor.PageA[level];
            Page* pLeaf = leaf.page;
            const unsigned count = pLeaf->countFlags & Page::CountMask;
            for (unsigned i = 0; i < count; ++i) {
                pLeaf->RecordAt(i).~Record();
            }
            pLeaf->countFlags = Page::LeafFlag;
            leaf.Release(*pFPol);

            // Release exhausted ancestors until a sibling is available or we reach the root.
            bool descended = false;
            --level;
            do {
                unsigned next = arCursor.uiPosA[level] + 1;
                Page* page = arCursor.PageA[level].page;
                if (next <= page->countFlags) {
                    Page* branch = page->AsBranch();
                    do {
                        arCursor.uiPosA[level] = next;
                        ++level;
                        arCursor.PageA[level].Assign(branch->data.branch.children[next]);
                        branch = arCursor.PageA[level].page->AsBranch();
                        next = 0;
                    } while (branch);
                    descended = true;
                } else {
                    if (level == 0) {
                        finished = true;
                        break;
                    }
                    Cursor::PageEntry& parent = arCursor.PageA[level];
                    page->countFlags = 0;
                    parent.Release(*pFPol);
                    --level;
                }
            } while (!descended);
        }

        unsigned i = 1;
        do {
            arCursor.PageA[i].pageIndex = 0;
            arCursor.uiPosA[i] = 0;
        } while (++i < uiDepth);
    } else {
        Page* pLeaf = pRoot;
        const unsigned count = pLeaf->countFlags & Page::CountMask;
        for (unsigned i = 0; i < count; ++i) {
            pLeaf->RecordAt(i).~Record();
        }
        pLeaf->countFlags = Page::LeafFlag;
    }

    // Keep the root page as the only leaf of the empty tree.
    pRoot->countFlags = Page::LeafFlag;
    arCursor.uiDepth = 1;
    uiDepth = 1;
    uiActive = 0;
}
}   // namespace f4m_141cb0790
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
