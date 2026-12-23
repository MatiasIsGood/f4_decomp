// src/f4staging/f4blk_141ce0000_c_o2_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSReadWriteLock.h"
#include <string.h>
#include <new>

// @f4 0x141cec150
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141cec150 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// Names and layouts: PC_PDB_2019 (BSTextureArray::MasterTexture, BSResource::ID and the B+ tree of virtual indices).
namespace BSResource
{
    struct FileID
    {
        // the file and extension hashes are one 64-bit key
        FileID& operator=(const FileID& arRhs)
        {
            const uint64_t uiKey = (static_cast<uint64_t>(arRhs.uiExt) << 32) | arRhs.uiFile;
            uiFile = static_cast<uint32_t>(uiKey);
            uiExt = static_cast<uint32_t>(uiKey >> 32);
            return *this;
        }

        uint32_t uiFile;
        uint32_t uiExt;
    };

    struct ID : FileID
    {
        ID() { uiFile = 0; uiExt = 0; uiDir = 0; }
        ID(const ID& arRhs)
        {
            uiFile = arRhs.uiFile;
            uiExt = arRhs.uiExt;
            uiDir = arRhs.uiDir;
        }
        ID& operator=(const ID& arRhs)
        {
            uiDir = arRhs.uiDir;
            FileID::operator=(arRhs);
            return *this;
        }

        uint32_t uiDir;
    };
}

namespace BSTextureStreamer
{
    bool RequestPrefetch(const BSResource::ID& arID, uint32_t auiMinLOD, uint32_t auiPriority);
}

// the renderer's frame counter
extern uint32_t DAT_146541f8c;

namespace BSBTreeFile
{
    class MemoryPager
    {
    public:
        bool AllocatePage(void*& page, uint64_t& index);
        uint32_t uiPageSize;
    };
}

namespace BSTextureArray
{
    class PagerType : public BSBTreeFile::MemoryPager
    {
    };
}


namespace BSBTreeFile
{
// The final word of each 2048-byte page holds its active count and leaf flag.
template<class Key, unsigned int PageSize>
struct PageBasics
{
    struct InteriorNode
    {
        uint32_t QActiveCount() const { return uiFlags; }

        template<class PagePtr> bool GetLeft(uint32_t auiPos, PagePtr& arLeft) const
        {
            return auiPos ? (arLeft.pV = reinterpret_cast<void*>(uiPageIndexA[auiPos - 1]), true) : false;
        }

        template<class PagePtr> bool GetRight(uint32_t auiPos, PagePtr& arRight) const
        {
            return auiPos + 1 <= QActiveCount() ? (arRight.pV = reinterpret_cast<void*>(uiPageIndexA[auiPos + 1]), true) : false;
        }

        Key KeyA[100];
        uint64_t uiPageIndexA[101];
        uint64_t unk7D8, unk7E0, unk7E8, unk7F0;
        uint32_t unk7F8, uiFlags;
    };

};

template<class EntryType, class Key, unsigned int PageSize>
struct PGFSEDL
{
    typedef EntryType Value;
    typedef typename PageBasics<Key, PageSize>::InteriorNode InteriorNode;
    struct LeafNode
    {
        uint32_t QActiveCount() const { return uiFlags & 0x7fffffff; }
        void SetActiveCount(uint32_t auiCount) { uiFlags = auiCount | 0x80000000; }

        EntryType EntryA[126];
        uint64_t unk7E0, unk7E8, unk7F0;
        uint32_t unk7F8, uiFlags;
    };

    static bool BalancedInsert(LeafNode* __restrict left, LeafNode* __restrict right, LeafNode* __restrict node,
                               const Value& entry, uint32_t pos, InteriorNode* __restrict parent,
                               uint32_t parentPos, uint32_t& dirtyFlags);
    static void InsertSplit(LeafNode* __restrict left, LeafNode* __restrict right, const Value& entry,
                            uint32_t pos, Key& key);
};

template<class Pager, class Pages, unsigned int Depth>
class BPTree
{
public:
    typedef typename Pages::Value IDToVirtualEntry;
    typedef typename Pages::LeafNode LeafNode;
    typedef typename Pages::InteriorNode InteriorNode;
    struct PagePtr
    {
        PagePtr() : pV(0) {}

        union
        {
            InteriorNode* pIN;
            LeafNode* pLN;
            void* pV;
        };
    };

    struct Cursor
    {
        struct PageEntry
        {
            PagePtr pPage;
            uint64_t uiPageIndex;
        };

        PageEntry PageA[Depth];
        uint32_t uiPosA[Depth];
        uint32_t uiDepth;
    };


    Pager* pFPol;
    PagePtr pRoot;
    uint64_t uiRootPageIndex;
    uint32_t uiActive;
    uint32_t uiDepth;

    bool CursorGoto(Cursor& cursor, const BSResource::ID& id) const;

private:
    bool CursorInsertSplitNonRoot(Cursor& cursor, LeafNode* page, const IDToVirtualEntry& entry,
                                  uint32_t pos, uint32_t parentPos);
    void NewRoot(const BSResource::ID& key, uint64_t pageIndex);

public:
    bool GetVirtualIndex(const Cursor& arCursor, uint32_t& aruiVirtualIndex) const
    {
        if (arCursor.uiDepth == uiDepth)
        {
            const uint32_t uiLevel = uiDepth - 1;
            const LeafNode* pPage = arCursor.PageA[uiLevel].pPage.pLN;
            const uint32_t uiPos = arCursor.uiPosA[uiLevel];
            const bool bFound = uiPos < pPage->QActiveCount();
            if (bFound)
                aruiVirtualIndex = pPage->EntryA[uiPos].uiVirtualIndex;
            return bFound;
        }
        return false;
    }

    __forceinline bool BalancedInsert(const Cursor& arCursor, uint32_t auiParentLevel, LeafNode* apPage, const IDToVirtualEntry& arEntry,
                        uint32_t auiPos) const
    {
        PagePtr Left;
        PagePtr Right;
        InteriorNode* pParent = arCursor.PageA[auiParentLevel].pPage.pIN;
        const uint32_t uiParentPos = arCursor.uiPosA[auiParentLevel];
        bool bInserted = false;
        const uint32_t uiSiblings = pParent->GetLeft(uiParentPos, Left);
        const uint32_t bHasRight = pParent->GetRight(uiParentPos, Right);
        if (uiSiblings + bHasRight)
        {
            uint32_t uiDirtyFlags;
            bInserted = Pages::BalancedInsert(Left.pLN, Right.pLN, apPage, arEntry, auiPos, pParent, uiParentPos, uiDirtyFlags);
        }
        return bInserted;
    }

    __forceinline bool CursorInsertNonRoot(Cursor& arCursor, LeafNode* apPage, const IDToVirtualEntry& arEntry, uint32_t auiPos,
                                           uint32_t auiLevel)
    {
        const uint32_t uiParentLevel = auiLevel - 1;
        bool bInserted = BalancedInsert(arCursor, uiParentLevel, apPage, arEntry, auiPos);
        if (!bInserted)
            bInserted = CursorInsertSplitNonRoot(arCursor, apPage, arEntry, auiPos, uiParentLevel);
        return bInserted;
    }

    __forceinline void CursorInsert(Cursor& arCursor, const BSResource::ID& arID, uint32_t auiVirtualIndex)
    {
        const IDToVirtualEntry Entry(arID, auiVirtualIndex);
        const BSResource::ID ID(arID);
        if (arCursor.uiDepth != uiDepth)
            return;

        const uint32_t uiLevel = arCursor.uiDepth - 1;
        const uint32_t uiPos = arCursor.uiPosA[uiLevel];
        PagePtr pPage = arCursor.PageA[uiLevel].pPage;
        const uint32_t uiCount = pPage.pLN->QActiveCount();
        bool bInserted = false;
        if (uiCount < 126)
        {
            const uint32_t uiMove = uiCount - uiPos;
            if (uiMove)
            {
                IDToVirtualEntry* pSlot = &pPage.pLN->EntryA[uiPos];
                const uint32_t uiBytes = uiMove * static_cast<uint32_t>(sizeof(IDToVirtualEntry));
                memmove_s(pSlot + 1, uiBytes, pSlot, uiBytes);
            }
            if (&pPage.pLN->EntryA[uiPos])
            {
                if (IDToVirtualEntry* pEntry = &pPage.pLN->EntryA[uiPos])
                    new (pEntry) IDToVirtualEntry(ID, auiVirtualIndex);
            }
            pPage.pLN->SetActiveCount(uiCount + 1);
            bInserted = true;
        }
        else if (uiLevel)
        {
            bInserted = CursorInsertNonRoot(arCursor, pPage.pLN, Entry, uiPos, uiLevel);
        }
        else
        {
            BSResource::ID NewKey;
            uint64_t uiNewPageIndex = 0;
            void* pNewPage = 0;
            if (pFPol->AllocatePage(pNewPage, uiNewPageIndex))
            {
                Pages::InsertSplit(static_cast<LeafNode*>(pNewPage), pPage.pLN, Entry, uiPos, NewKey);
                NewRoot(NewKey, uiNewPageIndex);
                bInserted = true;
            }
        }
        if (bInserted)
            ++uiActive;
    }
};

}
template <class T>
struct VirtualArray : BSTArrayHeapAllocator, BSTArrayBase
{
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(QBuffer())[auiIndex]; }

    void RemoveLast() { --size; }

    uint32_t AddUninitialized()
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> Functor(this);
        return BSTArrayBase::AddUninitialized(Functor, QAllocSize(), sizeof(T));
    }

    uint32_t Add(const T& arItem)
    {
        const uint32_t uiIndex = AddUninitialized();
        new (&(*this)[uiIndex]) T(arItem);
        return uiIndex;
    }
};

namespace BSTextureArray
{
    struct Info
    {
        uint32_t uiWidth;
        uint32_t uiHeight;
        uint32_t uiFormat;
        uint32_t uiUserKey;
    };

    // stand-in for NiTexture (its NiObject part is the vtable and the reference count)
    class NiTextureBase
    {
    public:
        virtual ~NiTextureBase();

        uint32_t m_uiRefCount;
        const char* m_kName;
        uint32_t uiFlags;
        NiTextureBase* m_pkPrev;
        NiTextureBase* m_pkNext;
        void* spStream;
        void* pRendererTexture;
        uint8_t DesiredDegradeLevel;
        uint8_t SavedDegradeLevel;
        bool m_bIsDDX : 1;
        bool m_bIsSRGB : 1;
    };

    class Texture : public NiTextureBase
    {
    public:
        float* pfLODLevel;
        void* pLODLevelsBuffer;
        bool bDirty;
    };

    class MasterTexture : public Texture
    {
    public:
        struct IDToVirtualEntry
        {
            IDToVirtualEntry(const BSResource::ID& arID, uint32_t auiVirtualIndex) : ID(arID), uiVirtualIndex(auiVirtualIndex) {}

            BSResource::ID ID;
            uint32_t uiVirtualIndex;
        };

        typedef BSBTreeFile::PGFSEDL<IDToVirtualEntry, BSResource::ID, 2048> PageLayout;
        typedef BSBTreeFile::BPTree<PagerType, PageLayout, 7> Tree;
        typedef Tree::Cursor TreeCursor;

        struct PhysicalEntry;

        struct VirtualToPhysicalEntry
        {
            VirtualToPhysicalEntry(const BSResource::ID& arID)
                : ID(arID), uiRefCount(0), pEntry(0), uiPriority(0x7fffffff), uiLastPrefetchFrame(0) {}

            BSResource::ID ID;
            uint32_t uiRefCount;
            PhysicalEntry* pEntry;
            uint32_t uiPriority;
            uint32_t uiLastPrefetchFrame;
        };

    private:
        uint32_t GetVirtualIndex(const BSResource::ID& arID, bool abPrefetch) throw();

        TreeCursor Cursor;
        Info CreationInfo;
        PagerType Pg;
        Tree IDToVirtualTree;
        VirtualArray<VirtualToPhysicalEntry> VirtualToPhysicalA;
        VirtualArray<uint32_t> VirtualPriorizedA;
        VirtualArray<uint32_t> VirtualAvailableA;
        PhysicalEntry* PhysicalEntryA;
        PhysicalEntry* pFree;
        PhysicalEntry* pLRU;
        MasterTexture* pNext;
        BSReadWriteLock Lock;
        uint32_t uiTotalEntry;
        uint32_t uiUsedSlices;
        bool bMappingPending;
    };
}

static_assert(sizeof(BSTextureArray::MasterTexture) == 424, "Master texture size");

// src: PC_PDB_2019 0x141cec150
uint32_t BSTextureArray::MasterTexture::GetVirtualIndex(const BSResource::ID& arID, bool abPrefetch) throw()
{
    uint32_t uiVirtualIndex;
    if (!IDToVirtualTree.CursorGoto(Cursor, arID) || !IDToVirtualTree.GetVirtualIndex(Cursor, uiVirtualIndex))
    {
        VirtualArray<uint32_t>& rAvailable = VirtualAvailableA;
        if (rAvailable.size)
        {
            uiVirtualIndex = rAvailable[rAvailable.size - 1];
            VirtualAvailableA.RemoveLast();
            VirtualToPhysicalA[uiVirtualIndex].ID = arID;
            VirtualToPhysicalA[uiVirtualIndex].uiRefCount = 0;
            VirtualToPhysicalA[uiVirtualIndex].pEntry = 0;
            VirtualToPhysicalA[uiVirtualIndex].uiPriority = 0x7fffffff;
            VirtualToPhysicalA[uiVirtualIndex].uiLastPrefetchFrame = 0;
        }
        else
        {
            uiVirtualIndex = VirtualToPhysicalA.Add(VirtualToPhysicalEntry(arID));
        }
        IDToVirtualTree.CursorInsert(Cursor, arID, uiVirtualIndex);
        if (abPrefetch)
        {
            VirtualToPhysicalA[uiVirtualIndex].uiLastPrefetchFrame = DAT_146541f8c;
            BSTextureStreamer::RequestPrefetch(arID, 0, 2);
        }
    }
    ++VirtualToPhysicalA[uiVirtualIndex].uiRefCount;
    return uiVirtualIndex;
}
}   // namespace f4m_141cec150
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
