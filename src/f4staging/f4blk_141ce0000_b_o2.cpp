// src/f4staging/f4blk_141ce0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141ceb020
namespace f4m_141ceb020 {
// src: PC_PDB_2019 0x141ceb020

namespace BSTextureArray {

class PagerType;
class MasterTexture;

struct Info {
	unsigned int uiData[4];

	Info& operator=(const Info& arOther) {
		uiData[0] = arOther.uiData[0];
		uiData[1] = arOther.uiData[1];
		uiData[2] = arOther.uiData[2];
		uiData[3] = arOther.uiData[3];
		return *this;
	}
};

struct MasterTextureDB {
	struct Entry {
		Info Key;
		MasterTexture* pValue;
	};
};

} // namespace BSTextureArray

namespace BSBTreeFile {

template <class TEntry, class TKey, int PageSize>
struct PGFSEDL {
	enum { MAX_ENTRIES = (PageSize - 4) / sizeof(TEntry) };
	enum { MIN_ENTRIES = MAX_ENTRIES / 2 };

	struct LeafNode {
		TEntry Entries[MAX_ENTRIES];
		unsigned int uiPadding;
		unsigned int uiCountAndFlags;

		unsigned int GetCount() const {
			return uiCountAndFlags & 0x7fffffffU;
		}
		void SetLeafCount(unsigned int auiCount) {
			uiCountAndFlags = auiCount | 0x80000000U;
		}
	};

	static bool TryRemoveAt(LeafNode* apLeaf, TEntry& arPrev, unsigned int auiPos, unsigned int& arUnderflow) {
		bool bRemoved = false;
		unsigned int uiCount = apLeaf->GetCount();
		if (auiPos < uiCount) {
			unsigned int uiNewCount = uiCount - 1;
			TEntry* pEntry = &apLeaf->Entries[auiPos];
			arPrev = *pEntry;
			unsigned int uiShift = uiNewCount - auiPos;
			if (uiShift) {
				unsigned int uiBytes = uiShift * (unsigned int)sizeof(TEntry);
				memmove_s(pEntry, uiBytes, pEntry + 1, uiBytes);
			}
			apLeaf->SetLeafCount(uiNewCount);
			arUnderflow = (uiNewCount < MIN_ENTRIES) ? 1 : 0;
			bRemoved = true;
		}
		return bRemoved;
	}
};

template <class TPager, class TPage, int MaxDepth>
class BPTree : public TPage {
public:
	typedef typename TPage::LeafNode LeafNode;

	union PagePtr {
		LeafNode* pLeaf;
		unsigned __int64 uiRaw;
	};

	struct Cursor {
		struct PageEntry {
			PagePtr Ptr;
			unsigned __int64 uiIndex;
		};
		PageEntry PageA[MaxDepth];
		unsigned int uiPosA[MaxDepth];
		unsigned int uiDepth;
	};

private:
	TPager* pFPol;
	PagePtr pRoot;
	unsigned __int64 uiRootPageIndex;
	unsigned int uiActive;
	unsigned int uiDepth;

	bool CursorUnderflow(Cursor& arCursor, LeafNode* apLeaf, unsigned int auiLevel);

public:
	bool CursorRemoveAt(Cursor& arCursor, typename BSTextureArray::MasterTextureDB::Entry& arPrev);
};

template <class TPager, class TPage, int MaxDepth>
bool BPTree<TPager, TPage, MaxDepth>::CursorRemoveAt(Cursor& arCursor, typename BSTextureArray::MasterTextureDB::Entry& arPrev) {
	bool bRemoved = false;
	if (arCursor.uiDepth == uiDepth) {
		unsigned int uiLevel = arCursor.uiDepth - 1;
		unsigned int uiUnderflow = 0;
		unsigned int uiPos = arCursor.uiPosA[uiLevel];
		PagePtr pPage = arCursor.PageA[uiLevel].Ptr;
		bRemoved = TPage::TryRemoveAt(pPage.pLeaf, arPrev, uiPos, uiUnderflow);
		if (bRemoved == true) {
			--uiActive;
			if (uiUnderflow) {
				if (uiLevel > 0) {
					bRemoved = CursorUnderflow(arCursor, pPage.pLeaf, uiLevel - 1);
				} else if (pPage.pLeaf->GetCount() == 0) {
					pRoot.pLeaf->SetLeafCount(0);
					uiDepth = 1;
				}
			}
		}
	}
	return bRemoved;
}

template bool BPTree<BSTextureArray::PagerType, PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::CursorRemoveAt(
	BPTree<BSTextureArray::PagerType, PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::Cursor&,
	BSTextureArray::MasterTextureDB::Entry&);

} // namespace BSBTreeFile
}   // namespace f4m_141ceb020

// @f4 0x141ceb150
namespace f4m_141ceb150 {
// src: PC_PDB_2019 0x141ceb150

namespace BSResource {

struct ID {
	unsigned int uiData[3];

	ID& operator=(const ID& arOther) {
		uiData[2] = arOther.uiData[2];
		unsigned __int64 combined = (unsigned __int64)arOther.uiData[0] | ((unsigned __int64)arOther.uiData[1] << 32);
		uiData[0] = (unsigned int)combined;
		uiData[1] = (unsigned int)(combined >> 32);
		return *this;
	}
};

} // namespace BSResource

namespace BSTextureArray {

class PagerType;
namespace MasterTexture {

struct IDToVirtualEntry {
	BSResource::ID ID;
	unsigned int uiVirtualIndex;
};

} // namespace MasterTexture
} // namespace BSTextureArray

namespace BSBTreeFile {

template <class TEntry, class TKey, int PageSize>
struct PGFSEDL {
	enum { MAX_ENTRIES = (PageSize - 4) / sizeof(TEntry) };
	enum { MIN_ENTRIES = MAX_ENTRIES / 2 };
	enum { PAD_BYTES = PageSize - 4 - MAX_ENTRIES * sizeof(TEntry) };

	struct LeafNode {
		TEntry Entries[MAX_ENTRIES];
		char Padding[PAD_BYTES];
		unsigned int uiCountAndFlags;

		unsigned int GetCount() const {
			return uiCountAndFlags & 0x7fffffffU;
		}
		void SetLeafCount(unsigned int auiCount) {
			uiCountAndFlags = auiCount | 0x80000000U;
		}
	};

	static bool TryRemoveAt(LeafNode* apLeaf, TEntry& arPrev, unsigned int auiPos, unsigned int& arUnderflow) {
		bool bRemoved = false;
		unsigned int uiCount = apLeaf->GetCount();
		if (auiPos < uiCount) {
			unsigned int uiNewCount = uiCount - 1;
			TEntry* pEntry = &apLeaf->Entries[auiPos];
			arPrev = *pEntry;
			unsigned int uiShift = uiNewCount - auiPos;
			if (uiShift) {
				unsigned int uiBytes = uiShift * (unsigned int)sizeof(TEntry);
				memmove_s(pEntry, uiBytes, pEntry + 1, uiBytes);
			}
			apLeaf->SetLeafCount(uiNewCount);
			arUnderflow = (uiNewCount < MIN_ENTRIES) ? 1 : 0;
			bRemoved = true;
		}
		return bRemoved;
	}
};

template <class TPager, class TPage, int MaxDepth>
class BPTree : public TPage {
public:
	typedef typename TPage::LeafNode LeafNode;

	union PagePtr {
		LeafNode* pLeaf;
		unsigned __int64 uiRaw;
	};

	struct Cursor {
		struct PageEntry {
			PagePtr Ptr;
			unsigned __int64 uiIndex;
		};
		PageEntry PageA[MaxDepth];
		unsigned int uiPosA[MaxDepth];
		unsigned int uiDepth;
	};

private:
	TPager* pFPol;
	PagePtr pRoot;
	unsigned __int64 uiRootPageIndex;
	unsigned int uiActive;
	unsigned int uiDepth;

	bool CursorUnderflow(Cursor& arCursor, LeafNode* apLeaf, unsigned int auiLevel);

public:
	bool CursorRemoveAt(Cursor& arCursor, typename BSTextureArray::MasterTexture::IDToVirtualEntry& arPrev);
};

template <class TPager, class TPage, int MaxDepth>
bool BPTree<TPager, TPage, MaxDepth>::CursorRemoveAt(Cursor& arCursor, typename BSTextureArray::MasterTexture::IDToVirtualEntry& arPrev) {
	bool bRemoved = false;
	if (arCursor.uiDepth == uiDepth) {
		unsigned int uiLevel = arCursor.uiDepth - 1;
		unsigned int uiUnderflow = 0;
		unsigned int uiPos = arCursor.uiPosA[uiLevel];
		PagePtr pPage = arCursor.PageA[uiLevel].Ptr;
		bRemoved = TPage::TryRemoveAt(pPage.pLeaf, arPrev, uiPos, uiUnderflow);
		if (bRemoved == true) {
			--uiActive;
			if (uiUnderflow) {
				if (uiLevel > 0) {
					bRemoved = CursorUnderflow(arCursor, pPage.pLeaf, uiLevel - 1);
				} else if (pPage.pLeaf->GetCount() == 0) {
					pRoot.pLeaf->SetLeafCount(0);
					uiDepth = 1;
				}
			}
		}
	}
	return bRemoved;
}

template bool BPTree<BSTextureArray::PagerType, PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::CursorRemoveAt(
	BPTree<BSTextureArray::PagerType, PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::Cursor&,
	BSTextureArray::MasterTexture::IDToVirtualEntry&);

} // namespace BSBTreeFile
}   // namespace f4m_141ceb150

// @f4 0x141ceb280
namespace f4m_141ceb280 {
namespace BSTextureArray {
class PagerType;
struct MasterTexture;
struct Info { uint8_t data[16]; };
struct MasterTextureDB {
    struct Entry {
        Info Key;
        MasterTexture* pValue;
    };
};
}

namespace BSBTreeFile {
template<class Key, unsigned PageSize>
struct PageBasics {
    enum { maxKeys = (PageSize - 32) / (sizeof(Key) + sizeof(void*)) };
    struct InteriorNode {
        Key KeyA[maxKeys];
        void* ChildA[maxKeys + 1];
        uint8_t reserved[PageSize - maxKeys * sizeof(Key) - (maxKeys + 1) * sizeof(void*) - sizeof(unsigned)];
        unsigned uiCount;
    };
};

template<class Entry, class Key, unsigned PageSize>
struct PGFSEDL : PageBasics<Key, PageSize> {
    typedef typename PageBasics<Key, PageSize>::InteriorNode InteriorNode;
    typedef Entry EntryType;
    struct LeafNode { Entry EntryA[(PageSize - 32) / sizeof(Entry)]; };
    static bool BalancedInsert(LeafNode* __restrict left, LeafNode* __restrict right,
                               LeafNode* __restrict leaf, Entry const& entry, unsigned pos,
                               InteriorNode* __restrict parent, unsigned childPos, unsigned& dirtyMask);
};

template<class Pager, class Policy, unsigned MaxDepth>
class BPTree : public Policy {
    typedef typename Policy::InteriorNode InteriorNode;
    typedef typename Policy::LeafNode LeafNode;
    struct Cursor {
        struct PageEntry { InteriorNode* pPage; uint64_t uiPageIndex; };
        PageEntry PageA[MaxDepth];
        unsigned uiPosA[MaxDepth];
        unsigned uiDepth;
    };
    struct LeafPage {
        LeafNode* pPage;
        LeafPage() : pPage(nullptr) {}

        bool Read(void* page) {
            pPage = static_cast<LeafNode*>(page);
            return true;
        }
    };
    bool CursorTrySiblingOverflow(Cursor const&, LeafNode*, typename Policy::EntryType const&,
                                  unsigned, unsigned) const;
};

typedef PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048> TexturePolicy;

// src: PC_PDB_2019 0x141ceb280
template<>
bool BPTree<BSTextureArray::PagerType, TexturePolicy, 7>::CursorTrySiblingOverflow(
    Cursor const& arCursor, LeafNode* apLeaf, BSTextureArray::MasterTextureDB::Entry const& arEntry,
    unsigned auiLeafPos, unsigned auiParentIndex) const
{
    // Q14: Preserve the construction order of the sibling page handles.
    LeafPage left;
    InteriorNode* parent = arCursor.PageA[auiParentIndex].pPage;
    LeafPage right;
    unsigned pos = arCursor.uiPosA[auiParentIndex];
    unsigned siblings = pos != 0 ? left.Read(parent->ChildA[pos - 1]) : false;
    siblings += pos + 1 <= parent->uiCount ? right.Read(parent->ChildA[pos + 1]) : false;
    if (siblings) {
        unsigned uidirtyMask;
        return BalancedInsert(left.pPage, right.pPage, apLeaf, arEntry, auiLeafPos, parent, pos, uidirtyMask);
    }
    return false;
}
}
}   // namespace f4m_141ceb280

// @f4 0x141ceb330
namespace f4m_141ceb330 {
namespace BSResource
{
    struct ID
    {
        uint32_t uiFile;
        uint32_t uiExt;
        uint32_t uiDir;
    };
}

namespace BSTextureArray
{
    class PagerType;
    namespace MasterTexture
    {
        struct IDToVirtualEntry;
    }
}

namespace BSBTreeFile
{
    template <class TKey, unsigned int PAGE_SIZE>
    struct PageBasics
    {
        struct InteriorNode
        {
            TKey KeyA[100];
            void* ChildA[101];
            uint32_t uiReserved[9];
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
            const BSTextureArray::MasterTexture::IDToVirtualEntry& arEntry,
            unsigned int auiLeafPos,
            unsigned int auiParentIndex) const;

        TPager* pFPol;
        PagePtr pRoot;
        uint64_t uiRootPageIndex;
        unsigned int uiActive;
        unsigned int uiDepth;
    };
}

// src: PC_PDB_2019 0x141ceb330
template <>
bool BSBTreeFile::BPTree<
    BSTextureArray::PagerType,
    BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>,
    7>::CursorTrySiblingOverflow(
    const Cursor& arCursor,
    LeafNode* apLeaf,
    const BSTextureArray::MasterTexture::IDToVirtualEntry& arEntry,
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
}   // namespace f4m_141ceb330

// @f4 0x141ceb3e0
namespace f4m_141ceb3e0 {
namespace BSTextureArray {
struct Info {
    unsigned int uiWidth;
    unsigned int uiHeight;
    unsigned int uiFormat;
    unsigned int uiUserKey;
};
namespace MasterTextureDB {
struct Entry {
    Info Key;
    void* pValue;
};
}
}

namespace BSBTreeFile {
class MemoryPager {
public:
    void DeallocatePage(void* apPage);
};

template <class TKey, unsigned int uiPageSize>
struct PageBasics {
    enum {
        kPageSize = uiPageSize,
        kKeyCount = (uiPageSize - 32) / (sizeof(TKey) + sizeof(unsigned __int64))
    };
    struct InteriorNode {
        TKey KeyA[kKeyCount];
        unsigned __int64 uiPageIndexA[kKeyCount + 1];
    };
    static unsigned int* QFlagsAddr(void* apPage)
    {
        return reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(apPage) + uiPageSize -
                                               sizeof(unsigned int));
    }
    static const unsigned int* QFlagsAddr(const void* apPage)
    {
        return reinterpret_cast<const unsigned int*>(reinterpret_cast<const unsigned char*>(apPage) +
                                                     uiPageSize - sizeof(unsigned int));
    }
    static unsigned int QActiveCount(const InteriorNode* apNode) { return *QFlagsAddr(apNode); }
    static void SetActiveCount(InteriorNode* apNode, unsigned int auiCount) { *QFlagsAddr(apNode) = auiCount; }
    static InteriorNode* Underflow(InteriorNode* __restrict apLeft, InteriorNode* __restrict apRight, InteriorNode* __restrict apNode,
                                   unsigned int auiPos, InteriorNode* __restrict apParent,
                                   unsigned int auiParentPos, unsigned int& aruiDirtyMask);
    static void ShiftLeft(InteriorNode* apNode, unsigned int auiStart, unsigned int auiEnd);
};

template <class TEntry, class TKey, unsigned int uiPageSize>
struct PGFSEDL : public PageBasics<TKey, uiPageSize> {
    typedef PageBasics<TKey, uiPageSize> TPageBasics;
    struct LeafNode {
        TEntry EntryA[(uiPageSize - 32) / sizeof(TEntry)];
    };
    static LeafNode* Underflow(LeafNode* __restrict apLeft, LeafNode* __restrict apRight, LeafNode* __restrict apNode,
                               typename TPageBasics::InteriorNode* __restrict apParent, unsigned int auiPos,
                               unsigned int& aruiDirtyMask);
};

template <class TFPol, class TPolicy, int iMaxDepth>
class BPTree : public TPolicy {
public:
    class PagePtr {
    public:
        PagePtr() : pV(0) {}
        PagePtr(void* apPage) : pV(apPage) {}
        PagePtr(typename TPolicy::LeafNode* apLeafNode) : pLN(apLeafNode) {}
        PagePtr(typename TPolicy::TPageBasics::InteriorNode* apInteriorNode) : pIN(apInteriorNode) {}
        ~PagePtr() {}
        operator typename TPolicy::TPageBasics::InteriorNode*() const { return pIN; }
        operator const typename TPolicy::TPageBasics::InteriorNode*() const { return pIN; }
        operator typename TPolicy::LeafNode*() const { return pLN; }
        operator const typename TPolicy::LeafNode*() const { return pLN; }
        operator void*() const { return pV; }
        operator const void*() const { return pV; }
        operator bool() const { return pV != 0; }
        bool operator!() const { return pV == 0; }
        const PagePtr& operator=(void* apPage) { pV = apPage; return *this; }
        const PagePtr& operator=(typename TPolicy::LeafNode* apLeafNode) { pLN = apLeafNode; return *this; }
        const PagePtr& operator=(typename TPolicy::TPageBasics::InteriorNode* apInteriorNode)
        {
            pIN = apInteriorNode;
            return *this;
        }
        bool operator==(const typename TPolicy::LeafNode* apLeafNode) const { return pLN == apLeafNode; }
        bool operator==(const typename TPolicy::TPageBasics::InteriorNode* apInteriorNode) const
        {
            return pIN == apInteriorNode;
        }
        bool operator==(const void* apPage) const { return pV == apPage; }
        bool operator==(const PagePtr& arPagePtr) const { return pV == arPagePtr.pV; }
        union {
            typename TPolicy::TPageBasics::InteriorNode* pIN;
            typename TPolicy::LeafNode* pLN;
            void* pV;
        };
    };

    struct Cursor {
        struct PageEntry {
            PagePtr pPage;
            union {
                unsigned __int64 uiPageIndex;
                struct {
                    unsigned int uiLow;
                    unsigned int uiHigh;
                };
            };
        };
        PageEntry PageA[iMaxDepth];
        unsigned int uiPosA[iMaxDepth];
        unsigned int uiDepth;
    };

private:
    bool GetLeftSibling(PagePtr& arpSibling, const typename TPolicy::TPageBasics::InteriorNode* apParent,
                        unsigned int auiPos) const
    {
        if (auiPos != 0) {
            arpSibling = reinterpret_cast<void*>(apParent->uiPageIndexA[auiPos - 1]);
            return true;
        }
        return false;
    }
    bool GetRightSibling(PagePtr& arpSibling, const typename TPolicy::TPageBasics::InteriorNode* apParent,
                         unsigned int auiPos) const
    {
        if (auiPos + 1 <= TPolicy::TPageBasics::QActiveCount(apParent)) {
            arpSibling = reinterpret_cast<void*>(apParent->uiPageIndexA[auiPos + 1]);
            return true;
        }
        return false;
    }
    unsigned int GetSiblings(PagePtr& arpLeft, PagePtr& arpRight,
                             const typename TPolicy::TPageBasics::InteriorNode* apParent,
                             unsigned int auiPos) const
    {
        return GetLeftSibling(arpLeft, apParent, auiPos) + GetRightSibling(arpRight, apParent, auiPos);
    }

    bool CursorUnderflow(Cursor& arCursor, typename TPolicy::LeafNode* apLeaf, unsigned int auiParentIndex);

public:
    TFPol* pFPol;
    PagePtr pRoot;
    unsigned __int64 uiRootPageIndex;
    unsigned int uiActive;
    unsigned int uiDepth;
};

// src: PC_PDB_2019 0x141ceb3e0
template <class TFPol, class TPolicy, int iMaxDepth>
bool BPTree<TFPol, TPolicy, iMaxDepth>::CursorUnderflow(Cursor& arCursor, typename TPolicy::LeafNode* apLeaf,
                                                       unsigned int auiParentIndex)
{
    typedef typename TPolicy::TPageBasics TPageBasics;
    typedef typename TPageBasics::InteriorNode InteriorNode;

    PagePtr apNode = apLeaf;
    InteriorNode* apParent = arCursor.PageA[auiParentIndex].pPage;
    unsigned int uiChildPos;
    unsigned int uiPos = arCursor.uiPosA[auiParentIndex];
    PagePtr pleft;
    PagePtr pright;
    unsigned int uiSiblings = uiPos != 0 ? (pleft = reinterpret_cast<void*>(apParent->uiPageIndexA[uiPos - 1]), true) : false;
    uiSiblings += uiPos + 1 <= TPageBasics::QActiveCount(apParent)
                      ? (pright = reinterpret_cast<void*>(apParent->uiPageIndexA[uiPos + 1]), true)
                      : false;
    if (uiSiblings != 0) {
        unsigned int uidirtyMask;
        PagePtr pPage = TPolicy::Underflow(pleft, pright, apLeaf, apParent, uiPos, uidirtyMask);
        unsigned int uiParentPos = uiPos;
        unsigned int uiLevel = auiParentIndex + 1;
        unsigned int bDone = 0;

        do {
            if (!pPage)
                return true;

            uiChildPos = uiParentPos;
            if (pPage == apNode) {
                arCursor.PageA[uiLevel].pPage = (void*)0;
                arCursor.PageA[uiLevel].uiPageIndex = 0;
                arCursor.uiPosA[uiLevel] = 0xFFFFFFFF;
            } else if (pPage == pright) {
                uiChildPos = uiParentPos + 1;
            }

            pFPol->DeallocatePage(pPage);
            pleft = PagePtr();
            pright = PagePtr();
            apNode = apParent;

            if (auiParentIndex != 0) {
                if (TPageBasics::QActiveCount(apParent) > 42) {
                    unsigned int uiCount = TPageBasics::QActiveCount(apParent) - 1;
                    TPageBasics::ShiftLeft(apParent, uiChildPos - 1, uiCount);
                    TPageBasics::SetActiveCount(apParent, uiCount);
                    return true;
                }
                --auiParentIndex;
                uiParentPos = arCursor.uiPosA[auiParentIndex];
                apParent = arCursor.PageA[auiParentIndex].pPage;
                uiSiblings = uiParentPos != 0 ? (pleft = reinterpret_cast<void*>(apParent->uiPageIndexA[uiParentPos - 1]), true) : false;
                uiSiblings += uiParentPos + 1 <= TPageBasics::QActiveCount(apParent)
                                  ? (pright = reinterpret_cast<void*>(apParent->uiPageIndexA[uiParentPos + 1]), true)
                                  : false;
                if (uiSiblings != 0)
                    pPage = TPageBasics::Underflow(pleft, pright, static_cast<InteriorNode*>(apNode), uiChildPos,
                                                   apParent, uiParentPos, uidirtyMask);
                --uiLevel;
            } else {
                unsigned int uiCount = TPageBasics::QActiveCount(apParent);
                if (uiCount > 1) {
                    TPageBasics::ShiftLeft(apParent, uiChildPos - 1, uiCount - 1);
                    TPageBasics::SetActiveCount(apParent, uiCount - 1);
                } else {
                    PagePtr pnewRoot = reinterpret_cast<void*>(apParent->uiPageIndexA[0]);
                    memcpy_s(pRoot, 2048, pnewRoot, 2048);
                    pFPol->DeallocatePage(pnewRoot);
                    // Keep the null sibling available across the cursor shift (L0339).
                    pright = PagePtr();
                    bDone = 1;
                    unsigned int i = uiDepth - 1;
                    while (i > 1) {
                        unsigned int prev = i - 1;
                        arCursor.uiPosA[prev] = arCursor.uiPosA[i];
                        arCursor.PageA[prev].pPage = arCursor.PageA[i].pPage;
                        arCursor.PageA[prev].uiPageIndex = arCursor.PageA[i].uiPageIndex;
                        i = prev;
                    }
                    uiLevel = uiDepth - 1;
                    arCursor.PageA[uiLevel].pPage = (void*)0;
                    // L0236: clear both halves so VC2012 can share the zero before combining stores.
                    arCursor.PageA[uiLevel].uiLow = 0;
                    arCursor.PageA[uiLevel].uiHigh = 0;
                    arCursor.uiPosA[uiLevel] = 0xFFFFFFFF;
                    uiDepth = uiLevel;
                }
                pPage = pright;
            }
        } while (!bDone);
        return true;
    }
    return false;
}
}

namespace BSTextureArray {
class PagerType : public BSBTreeFile::MemoryPager {};
}

template class BSBTreeFile::BPTree<BSTextureArray::PagerType,
                                   BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry,
                                                        BSTextureArray::Info, 2048>,
                                   7>;
}   // namespace f4m_141ceb3e0

// @f4 0x141ceb6e0
namespace f4m_141ceb6e0 {
namespace BSResource {
struct ID {
    unsigned int uiRaw;
    unsigned int unk04;
    unsigned int unk08;
};
}

namespace BSTextureArray {
namespace MasterTexture {
struct IDToVirtualEntry {
    BSResource::ID ID;
    void* pVirtualEntry;
};
}
}

namespace BSBTreeFile {
class MemoryPager {
public:
    void DeallocatePage(void* apPage);
};

template <class TKey, unsigned int uiPageSize>
struct PageBasics {
    enum {
        kPageSize = uiPageSize,
        kKeyCount = (uiPageSize - 32) / (sizeof(TKey) + sizeof(unsigned __int64))
    };
    struct InteriorNode {
        TKey KeyA[kKeyCount];
        unsigned __int64 uiPageIndexA[kKeyCount + 1];
    };
    static unsigned int* QFlagsAddr(void* apPage)
    {
        return reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(apPage) + uiPageSize -
                                               sizeof(unsigned int));
    }
    static const unsigned int* QFlagsAddr(const void* apPage)
    {
        return reinterpret_cast<const unsigned int*>(reinterpret_cast<const unsigned char*>(apPage) +
                                                     uiPageSize - sizeof(unsigned int));
    }
    static unsigned int QActiveCount(const InteriorNode* apNode) { return *QFlagsAddr(apNode); }
    static void SetActiveCount(InteriorNode* apNode, unsigned int auiCount) { *QFlagsAddr(apNode) = auiCount; }
    static InteriorNode* Underflow(InteriorNode* __restrict apLeft, InteriorNode* __restrict apRight, InteriorNode* __restrict apNode,
                                   unsigned int auiPos, InteriorNode* __restrict apParent,
                                   unsigned int auiParentPos, unsigned int& aruiDirtyMask);
    static void ShiftLeft(InteriorNode* apNode, unsigned int auiStart, unsigned int auiEnd);
};

template <class TEntry, class TKey, unsigned int uiPageSize>
struct PGFSEDL : public PageBasics<TKey, uiPageSize> {
    typedef PageBasics<TKey, uiPageSize> TPageBasics;
    struct LeafNode {
        TEntry EntryA[(uiPageSize - 32) / sizeof(TEntry)];
    };
    static LeafNode* Underflow(LeafNode* __restrict apLeft, LeafNode* __restrict apRight, LeafNode* __restrict apNode,
                               typename TPageBasics::InteriorNode* __restrict apParent, unsigned int auiPos,
                               unsigned int& aruiDirtyMask);
};

template <class TFPol, class TPolicy, int iMaxDepth>
class BPTree : public TPolicy {
public:
    class PagePtr {
    public:
        PagePtr() : pV(0) {}
        PagePtr(void* apPage) : pV(apPage) {}
        PagePtr(typename TPolicy::LeafNode* apLeafNode) : pLN(apLeafNode) {}
        PagePtr(typename TPolicy::TPageBasics::InteriorNode* apInteriorNode) : pIN(apInteriorNode) {}
        ~PagePtr() {}
        operator typename TPolicy::TPageBasics::InteriorNode*() const { return pIN; }
        operator const typename TPolicy::TPageBasics::InteriorNode*() const { return pIN; }
        operator typename TPolicy::LeafNode*() const { return pLN; }
        operator const typename TPolicy::LeafNode*() const { return pLN; }
        operator void*() const { return pV; }
        operator const void*() const { return pV; }
        operator bool() const { return pV != 0; }
        bool operator!() const { return pV == 0; }
        const PagePtr& operator=(void* apPage) { pV = apPage; return *this; }
        const PagePtr& operator=(typename TPolicy::LeafNode* apLeafNode) { pLN = apLeafNode; return *this; }
        const PagePtr& operator=(typename TPolicy::TPageBasics::InteriorNode* apInteriorNode)
        {
            pIN = apInteriorNode;
            return *this;
        }
        bool operator==(const typename TPolicy::LeafNode* apLeafNode) const { return pLN == apLeafNode; }
        bool operator==(const typename TPolicy::TPageBasics::InteriorNode* apInteriorNode) const
        {
            return pIN == apInteriorNode;
        }
        bool operator==(const void* apPage) const { return pV == apPage; }
        bool operator==(const PagePtr& arPagePtr) const { return pV == arPagePtr.pV; }
        union {
            typename TPolicy::TPageBasics::InteriorNode* pIN;
            typename TPolicy::LeafNode* pLN;
            void* pV;
        };
    };

    struct Cursor {
        struct PageEntry {
            PagePtr pPage;
            union {
                unsigned __int64 uiPageIndex;
                struct {
                    unsigned int uiLow;
                    unsigned int uiHigh;
                };
            };
        };
        PageEntry PageA[iMaxDepth];
        unsigned int uiPosA[iMaxDepth];
        unsigned int uiDepth;
    };

private:
    bool GetLeftSibling(PagePtr& arpSibling, const typename TPolicy::TPageBasics::InteriorNode* apParent,
                        unsigned int auiPos) const
    {
        if (auiPos != 0) {
            arpSibling = reinterpret_cast<void*>(apParent->uiPageIndexA[auiPos - 1]);
            return true;
        }
        return false;
    }
    bool GetRightSibling(PagePtr& arpSibling, const typename TPolicy::TPageBasics::InteriorNode* apParent,
                         unsigned int auiPos) const
    {
        if (auiPos + 1 <= TPolicy::TPageBasics::QActiveCount(apParent)) {
            arpSibling = reinterpret_cast<void*>(apParent->uiPageIndexA[auiPos + 1]);
            return true;
        }
        return false;
    }
    unsigned int GetSiblings(PagePtr& arpLeft, PagePtr& arpRight,
                             const typename TPolicy::TPageBasics::InteriorNode* apParent,
                             unsigned int auiPos) const
    {
        return GetLeftSibling(arpLeft, apParent, auiPos) + GetRightSibling(arpRight, apParent, auiPos);
    }

    bool CursorUnderflow(Cursor& arCursor, typename TPolicy::LeafNode* apLeaf, unsigned int auiParentIndex);

public:
    TFPol* pFPol;
    PagePtr pRoot;
    unsigned __int64 uiRootPageIndex;
    unsigned int uiActive;
    unsigned int uiDepth;
};

// src: PC_PDB_2019 0x141ceb6e0
template <class TFPol, class TPolicy, int iMaxDepth>
bool BPTree<TFPol, TPolicy, iMaxDepth>::CursorUnderflow(Cursor& arCursor, typename TPolicy::LeafNode* apLeaf,
                                                       unsigned int auiParentIndex)
{
    typedef typename TPolicy::TPageBasics TPageBasics;
    typedef typename TPageBasics::InteriorNode InteriorNode;

    PagePtr apNode = apLeaf;
    InteriorNode* apParent = arCursor.PageA[auiParentIndex].pPage;
    unsigned int uiChildPos;
    unsigned int uiPos = arCursor.uiPosA[auiParentIndex];
    PagePtr pleft;
    PagePtr pright;
    unsigned int uiSiblings = uiPos != 0 ? (pleft = reinterpret_cast<void*>(apParent->uiPageIndexA[uiPos - 1]), true) : false;
    uiSiblings += uiPos + 1 <= TPageBasics::QActiveCount(apParent)
                      ? (pright = reinterpret_cast<void*>(apParent->uiPageIndexA[uiPos + 1]), true)
                      : false;
    if (uiSiblings != 0) {
        unsigned int uidirtyMask;
        PagePtr pPage = TPolicy::Underflow(pleft, pright, apLeaf, apParent, uiPos, uidirtyMask);
        unsigned int uiParentPos = uiPos;
        unsigned int uiLevel = auiParentIndex + 1;
        unsigned int bDone = 0;

        do {
            if (!pPage)
                return true;

            uiChildPos = uiParentPos;
            if (pPage == apNode) {
                arCursor.PageA[uiLevel].pPage = (void*)0;
                arCursor.PageA[uiLevel].uiPageIndex = 0;
                arCursor.uiPosA[uiLevel] = 0xFFFFFFFF;
            } else if (pPage == pright) {
                uiChildPos = uiParentPos + 1;
            }

            pFPol->DeallocatePage(pPage);
            pleft = PagePtr();
            pright = PagePtr();
            apNode = apParent;

            if (auiParentIndex != 0) {
                if (TPageBasics::QActiveCount(apParent) > 50) {
                    unsigned int uiCount = TPageBasics::QActiveCount(apParent) - 1;
                    TPageBasics::ShiftLeft(apParent, uiChildPos - 1, uiCount);
                    TPageBasics::SetActiveCount(apParent, uiCount);
                    return true;
                }
                --auiParentIndex;
                uiParentPos = arCursor.uiPosA[auiParentIndex];
                apParent = arCursor.PageA[auiParentIndex].pPage;
                uiSiblings = uiParentPos != 0 ? (pleft = reinterpret_cast<void*>(apParent->uiPageIndexA[uiParentPos - 1]), true) : false;
                uiSiblings += uiParentPos + 1 <= TPageBasics::QActiveCount(apParent)
                                  ? (pright = reinterpret_cast<void*>(apParent->uiPageIndexA[uiParentPos + 1]), true)
                                  : false;
                if (uiSiblings != 0)
                    pPage = TPageBasics::Underflow(pleft, pright, static_cast<InteriorNode*>(apNode), uiChildPos,
                                                   apParent, uiParentPos, uidirtyMask);
                --uiLevel;
            } else {
                unsigned int uiCount = TPageBasics::QActiveCount(apParent);
                if (uiCount > 1) {
                    TPageBasics::ShiftLeft(apParent, uiChildPos - 1, uiCount - 1);
                    TPageBasics::SetActiveCount(apParent, uiCount - 1);
                } else {
                    PagePtr pnewRoot = reinterpret_cast<void*>(apParent->uiPageIndexA[0]);
                    memcpy_s(pRoot, 2048, pnewRoot, 2048);
                    pFPol->DeallocatePage(pnewRoot);
                    // Keep the null sibling available across the cursor shift (L0339).
                    pright = PagePtr();
                    bDone = 1;
                    unsigned int i = uiDepth - 1;
                    while (i > 1) {
                        unsigned int prev = i - 1;
                        arCursor.uiPosA[prev] = arCursor.uiPosA[i];
                        arCursor.PageA[prev].pPage = arCursor.PageA[i].pPage;
                        arCursor.PageA[prev].uiPageIndex = arCursor.PageA[i].uiPageIndex;
                        i = prev;
                    }
                    uiLevel = uiDepth - 1;
                    arCursor.PageA[uiLevel].pPage = (void*)0;
                    // L0236: clear both halves so VC2012 can share the zero before combining stores.
                    arCursor.PageA[uiLevel].uiLow = 0;
                    arCursor.PageA[uiLevel].uiHigh = 0;
                    arCursor.uiPosA[uiLevel] = 0xFFFFFFFF;
                    uiDepth = uiLevel;
                }
                pPage = pright;
            }
        } while (!bDone);
        return true;
    }
    return false;
}
}

namespace BSTextureArray {
class PagerType : public BSBTreeFile::MemoryPager {};
}

template class BSBTreeFile::BPTree<BSTextureArray::PagerType,
                                   BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry,
                                                        BSResource::ID, 2048>,
                                   7>;
}   // namespace f4m_141ceb6e0

// @f4 0x141ceb9e0
namespace f4m_141ceb9e0 {
extern "C" uint8_t DAT_1461e0900;

struct Slot_141ceb9e0 {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    int32_t f18;
    uint32_t f1c;
};

struct Node_141ceb9e0 {
    Node_141ceb9e0* next;
    Node_141ceb9e0* prev;
    uint32_t unk10;
    uint32_t idx;
    uint64_t unk18;
};

struct Self_141ceb9e0 {
    uint8_t unk0[0x38];
    void* f38;
    uint8_t unk40[0x128 - 0x40];
    Slot_141ceb9e0* slots;
    uint8_t unk130[0x170 - 0x130];
    Node_141ceb9e0* base;
    Node_141ceb9e0* head;
    uint8_t unk180[0x19c - 0x180];
    int32_t count;
};

void FUN_141d100d0(void* g, void* f38, uint16_t idx);

void FUN_141ceb9e0(Self_141ceb9e0* self, Node_141ceb9e0* node) {
    Slot_141ceb9e0* s = &self->slots[node->idx];
    s->f10 = 0;
    s->f18 = 0x7FFFFFFF;
    Node_141ceb9e0* head = self->head;
    if (head) {
        node->prev = head;
        node->next = self->head->next;
        self->head->next->prev = node;
        self->head->next = node;
        self->head = node;
    } else {
        node->prev = node;
        node->next = node;
        self->head = node;
    }
    node->idx = (uint32_t)-1;
    if (self->f38) {
        FUN_141d100d0(&DAT_1461e0900, self->f38, (uint16_t)(node - self->base));
    }
    --self->count;
}
}   // namespace f4m_141ceb9e0

// @f4 0x141cebad0
namespace f4m_141cebad0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_141cebad0(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_141cebad0

// @f4 0x141cebcc0
namespace f4m_141cebcc0 {
// src: PC_PDB_2019 0x141cebcc0

namespace BSTextureArray {

class MasterTexture {
public:
    struct PhysicalEntry {
        PhysicalEntry* pLeft;
        PhysicalEntry* pRight;
        unsigned int uiPinCount;
        unsigned int uiVirtualIndex;
        volatile unsigned int uiReadComplete;
    };

    struct VirtualToPhysicalEntry {
        void* pUnknown0;
        void* pUnknown8;
        PhysicalEntry* pPhysical;
        unsigned int uiPriority;
        unsigned int uiUnused1C;
    };

    PhysicalEntry* GetFromLRU(unsigned int auiPriority);

    char _pad0[0x128];
    VirtualToPhysicalEntry* VirtualToPhysicalA;
    char _pad1[0x50];
    PhysicalEntry* pLRU;
};

} // namespace BSTextureArray

BSTextureArray::MasterTexture::PhysicalEntry* BSTextureArray::MasterTexture::GetFromLRU(unsigned int auiPriority)
{
    PhysicalEntry* pCurrent = pLRU;
    PhysicalEntry* pBest = 0;
    unsigned int uiBestPriority = 0;
    unsigned int uiPriority = VirtualToPhysicalA[pCurrent->uiVirtualIndex].uiPriority & 0x7FFFFFFFu;

    do {
        if (pCurrent->uiReadComplete &&
            uiPriority > auiPriority &&
            (!pBest || uiPriority > uiBestPriority)) {
            pBest = pCurrent;
            uiBestPriority = uiPriority;
        }
        pCurrent = pCurrent->pRight;
        uiPriority = VirtualToPhysicalA[pCurrent->uiVirtualIndex].uiPriority & 0x7FFFFFFFu;
    } while (pCurrent != pLRU);

    if (pBest) {
        PhysicalEntry* pRight = pBest->pRight;
        if (pRight) {
            if (pRight == pBest) {
                pLRU = 0;
            } else {
                if (pLRU == pBest)
                    pLRU = pRight;
                pRight->pLeft = pBest->pLeft;
                pBest->pLeft->pRight = pRight;
            }
            pBest->pRight = 0;
            pBest->pLeft = 0;
        }
        VirtualToPhysicalA[pBest->uiVirtualIndex].pPhysical = 0;
    }
    return pBest;
}
}   // namespace f4m_141cebcc0

// @f4 0x141cebfc0
namespace f4m_141cebfc0 {
// src: reasoned name unknown; kept as the placeholder.

void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);

struct Lock141cebfc0 {
    uint8_t unk00[8];
};

// Scoped lock: acquires on construction, releases on destruction when held.
struct LockGuard141cebfc0 {
    Lock141cebfc0* lock;
    explicit LockGuard141cebfc0(Lock141cebfc0* l) : lock(l) { FUN_141b10930(lock); }
    ~LockGuard141cebfc0() { if (lock) FUN_141b10bf0(lock); }
};

struct Physical141cebfc0 {
    uint8_t unk00[0x20];
};

struct VirtualEntry141cebfc0 {
    uint8_t unk00[0x10];
    Physical141cebfc0* physical;
    uint8_t unk18[0x8];
};

struct MasterTexture141cebfc0 {
    uint8_t unk00[0x128];
    VirtualEntry141cebfc0* entries;
    uint8_t unk130[0x170 - 0x130];
    Physical141cebfc0* physicalBase;
    uint8_t unk178[0x190 - 0x178];
    Lock141cebfc0 lock;

    void FUN_141cebfc0(uint32_t* out, uint32_t stride, const uint32_t* handles, uint32_t count);
};

// Translates virtual handles into physical slot indices, writing 0 for invalid or unmapped handles.
void MasterTexture141cebfc0::FUN_141cebfc0(uint32_t* out, uint32_t stride, const uint32_t* handles, uint32_t count)
{
    LockGuard141cebfc0 guard(&lock);
    for (uint32_t i = 0; i < count; ++i) {
        uint32_t handle = *handles;
        Physical141cebfc0* physical;
        if (handle != 0xFFFFFFFF && (physical = entries[handle].physical) != 0) {
            *out = (uint16_t)(physical - physicalBase);
        } else {
            *out = 0;
        }
        out = (uint32_t*)((char*)out + stride);
        ++handles;
    }
}
}   // namespace f4m_141cebfc0
