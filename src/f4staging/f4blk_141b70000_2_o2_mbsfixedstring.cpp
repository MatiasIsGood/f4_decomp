// src/f4staging/f4blk_141b70000_2_o2_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x141b72db0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_141b72db0 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

namespace BSBTreeFile
{
class MemoryPager
{
public:
    void DeallocatePage(void* apPage);
};

template <class Key, unsigned int PageSize>
struct PageBasics
{
    struct InteriorNode
    {
        Key KeyA[204];
        unsigned __int64 uiPageIndexA[205];
        unsigned int uiPad;
        unsigned int uiCount;
    };
};

template <class Value, class Key, unsigned int PageSize>
struct PGFSEDL : public PageBasics<Key, PageSize>
{
    struct LeafNode
    {
        Value EntryA[102];
        unsigned char aPad[12];
        unsigned int uiCount;
    };

    template <class F>
    static void ClearEach(LeafNode* apLeaf, F& arFunctor);
};
}

namespace BSResource
{
struct ID
{
    unsigned int uiFile;
    unsigned int uiExt;
    unsigned int uiDir;
};

namespace Archive2
{
namespace Index
{
class Pager : public BSBTreeFile::MemoryPager
{
};

struct EntryHeader
{
    ID NameID;
    unsigned char DataFileIndex;
    unsigned char ChunkCount;
    unsigned short ChunkOffsetOrType;
};

class Entry : public EntryHeader
{
public:
    unsigned __int64 uiData;
    BSFixedString looseNameText;
    BSFixedString stringName;
};
}
}
}

namespace BSBTreeFile
{
template <class PagerType, class Leaf, unsigned int Fanout>
class BPTree : public Leaf
{
public:
    struct PagePtr
    {
        union
        {
            typename Leaf::InteriorNode* pIN;
            typename Leaf::LeafNode* pLN;
            void* pV;
        };
    };

    struct Cursor
    {
        struct PageEntry
        {
            PagePtr pPage;
            unsigned __int64 uiPageIndex;
        };

        PageEntry PageA[Fanout];
        unsigned int uiPosA[Fanout];
        unsigned int uiDepth;
    };

    struct NOOPFunctor
    {
    };


    template <class F>
    void CursorClearEach(Cursor& arCursor, F& arFunctor);

    PagerType* pFPol;
    PagePtr pRoot;
    unsigned __int64 uiRootPageIndex;
    unsigned int uiActive;
    unsigned int uiDepth;
};

}

typedef BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096> Archive2Leaf;
typedef BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, Archive2Leaf, 16> Archive2Tree;

// src: reasoned, the leaf clear the game inlines (Entry's destructor releases its two strings)
inline void ClearLeaf(Archive2Leaf::LeafNode* apLeaf)
{
    const unsigned int uiCount = apLeaf->uiCount & 0x7fffffff;
    for (unsigned int uiIndex = 0; uiIndex < uiCount; ++uiIndex)
    {
        BSResource::Archive2::Index::Entry& rEntryData = apLeaf->EntryA[uiIndex];
        unsigned short usType = rEntryData.ChunkOffsetOrType;
        BSFixedString& rLoose = rEntryData.looseNameText;
        if (usType == 0)
            rLoose.~BSFixedString();
        rEntryData.stringName.~BSFixedString();
    }
    apLeaf->uiCount = 0x80000000;
}

inline Archive2Leaf::InteriorNode* AsInterior(Archive2Leaf::InteriorNode* apNode)
{
    return (apNode->uiCount & 0x80000000) != 0 ? 0 : apNode;
}

// src: PC_PDB_2019 0x141b72db0
template <>
template <>
void Archive2Tree::CursorClearEach<Archive2Tree::NOOPFunctor>(Cursor& arCursor, NOOPFunctor& arFunctor)
{
    static_assert(offsetof(Cursor,uiPosA)==0x100,"positions");
    static_assert(offsetof(Cursor,uiDepth)==0x140,"depth");
    static_assert(sizeof(Cursor::PageEntry)==16,"page entry");
    static_assert(offsetof(Cursor::PageEntry,uiPageIndex)==8,"index");
    static_assert(offsetof(Archive2Leaf::InteriorNode,uiPageIndexA)==0x990,"children");
    static_assert(offsetof(Archive2Leaf::InteriorNode,uiCount)==0xffc,"count");
    static_assert(sizeof(Archive2Leaf::InteriorNode)==4096,"page");
    if (uiDepth > 1)
    {
        unsigned int uiLevel = 0;
        if (arCursor.PageA[0].pPage.pIN != pRoot.pIN)
        {
            arCursor.PageA[0].pPage.pIN = pRoot.pIN;
            arCursor.PageA[0].uiPageIndex = uiRootPageIndex;
        }

        do
        {
            Archive2Leaf::InteriorNode* pNode = AsInterior(arCursor.PageA[uiLevel].pPage.pIN);
            if (pNode)
            {
                arCursor.uiPosA[uiLevel] = 0;
                ++uiLevel;
                if (arCursor.PageA[uiLevel].uiPageIndex != pNode->uiPageIndexA[0])
                {
                    arCursor.PageA[uiLevel].pPage.pIN = (Archive2Leaf::InteriorNode*)pNode->uiPageIndexA[0];
                    arCursor.PageA[uiLevel].uiPageIndex = pNode->uiPageIndexA[0];
                }
            }
            else
            {
                arCursor.uiPosA[uiLevel] = 0;
                ++uiLevel;
            }
        } while (uiLevel < uiDepth);
        --uiLevel;

        bool bFinished = false;
        while (!bFinished)
        {
            ClearLeaf(arCursor.PageA[uiLevel].pPage.pLN);
            pFPol->DeallocatePage(arCursor.PageA[uiLevel].pPage.pV);
            arCursor.PageA[uiLevel].uiPageIndex = 0;
            arCursor.PageA[uiLevel].pPage.pIN = 0;

            bool bDescended = false;
            --uiLevel;
            do
            {
                unsigned int uiPos = arCursor.uiPosA[uiLevel] + 1;
                Archive2Leaf::InteriorNode* pPage = arCursor.PageA[uiLevel].pPage.pIN;
                if (uiPos <= pPage->uiCount)
                {
                    Archive2Leaf::InteriorNode* pNode = AsInterior(pPage);
                    unsigned int uiDepthAt = uiLevel;
                    do
                    {
                        arCursor.uiPosA[uiDepthAt] = uiPos;
                        ++uiDepthAt;
                        arCursor.PageA[uiDepthAt].pPage.pIN = (Archive2Leaf::InteriorNode*)pNode->uiPageIndexA[uiPos];
                        arCursor.PageA[uiDepthAt].uiPageIndex = pNode->uiPageIndexA[uiPos];
                        pNode = AsInterior(arCursor.PageA[uiDepthAt].pPage.pIN);
                        uiPos = 0;
                    } while (pNode);
                    uiLevel = uiDepthAt;
                    bDescended = true;
                }
                else
                {
                    if (uiLevel == 0)
                    {
                        bFinished = true;
                        break;
                    }
                    Cursor::PageEntry& rParent = arCursor.PageA[uiLevel];
                    pPage->uiCount = 0;
                    pFPol->DeallocatePage(rParent.pPage.pV);
                    rParent.uiPageIndex = 0;
                    rParent.pPage.pIN = 0;
                    --uiLevel;
                }
            } while (!bDescended);
        }

        unsigned int uiIndex = 1;
        do
        {
            arCursor.PageA[uiIndex].uiPageIndex = 0;
            arCursor.uiPosA[uiIndex] = 0;
        } while (++uiIndex < uiDepth);
    }
    else
    {
        ClearEach(pRoot.pLN, arFunctor);
    }
    pRoot.pIN->uiCount = 0x80000000;
    arCursor.uiDepth = 1;
    uiDepth = 1;
    uiActive = 0;
}
}   // namespace f4m_141b72db0
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
