// src/f4staging/f4blk_141cb0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <new.h>
#include <string.h>

// @f4 0x141cb4540
namespace f4m_141cb4540 {
// src: PC_PDB_2019 0x141cb4540
// Template shapes from verified donors 141b780c0 (PGFSEDL/PageBasics) and
// 141ceae10 (PageBasics helpers); body reconstructed from the 0x141cb4540 listing.

namespace BSResource {
struct FileID {
private:
    unsigned uiFile;
    unsigned uiExt;

public:
    unsigned long long QFileAndExt() const
    {
        return (static_cast<unsigned long long>(uiExt) << 32) | uiFile;
    }
    const FileID& operator=(const FileID& arOther)
    {
        SetFileAndExt(arOther.QFileAndExt());
        return *this;
    }

protected:
    void SetFileAndExt(unsigned long long value)
    {
        uiFile = static_cast<unsigned>(value);
        uiExt = static_cast<unsigned>(value >> 32);
    }
};
struct ID : FileID {
private:
    unsigned uiDir;

public:
    const ID& operator=(const ID& arOther)
    {
        uiDir = arOther.uiDir;
        SetFileAndExt(arOther.QFileAndExt());
        return *this;
    }
};
} // namespace BSResource

namespace BSGraphics {
struct TextureHeader {
    union {
        unsigned long long ui64;
        struct {
            unsigned short uiHeight;
            unsigned short uiWidth;
            unsigned char uiMipCount;
            unsigned char uiFormat;
            unsigned char uiFlags;
            unsigned char uiTilemode;
        };
    };
};
} // namespace BSGraphics

namespace BSTextureStreamer {

struct ChunkDesc {
    unsigned long long uiDataFileOffset;
    unsigned int uiSize;
    unsigned int uiUncompressedSize;
    unsigned short usMipFirst;
    unsigned short usMipLast;
    unsigned int uiPadding;
};

struct TextureDescHeader {
    BSResource::ID ID;
    unsigned char ucDataFileIndex;
    unsigned char ucChunkCount;
    unsigned short usChunkOffset;
};

template<class T>
struct NativeDesc : public TextureDescHeader {
    NativeDesc(const NativeDesc& arOther);
    const BSResource::ID& QKey() const { return ID; }

    T Info;
    ChunkDesc ChunkA[4];
    BSFixedString StreamName;
};

} // namespace BSTextureStreamer

namespace BSBTreeFile {
template<class Key, int PageSize>
struct PageBasics {
    struct InteriorNode {
        enum { keyCapacity = (PageSize - sizeof(unsigned) - sizeof(uint64_t)) / (sizeof(Key) + sizeof(uint64_t)) };
        Key KeyA[keyCapacity];
        uint64_t uiPageIndexA[keyCapacity + 1];
    };

    static unsigned* QFlagsAddr(void* apPage)
    {
        return static_cast<unsigned*>(apPage) + PageSize / sizeof(unsigned) - 1;
    }

    static const unsigned* QFlagsAddr(const void* apPage)
    {
        return static_cast<const unsigned*>(apPage) + PageSize / sizeof(unsigned) - 1;
    }
};

template<class Entry, class Key, int PageSize>
struct PGFSEDL : PageBasics<Key, PageSize> {
    enum {
        eMaxEntries = ((PageSize - sizeof(unsigned)) / sizeof(Entry)) & ~1u
    };

    struct LeafNode {
        Entry EntryA[eMaxEntries];
    };

    static unsigned QActiveCount(const LeafNode* apNode)
    {
        return *PageBasics<Key, PageSize>::QFlagsAddr(apNode) & 0x7fffffffu;
    }

    static void SetActiveCount(LeafNode* apNode, unsigned auiCount)
    {
        *PageBasics<Key, PageSize>::QFlagsAddr(apNode) = auiCount | 0x80000000u;
    }

private:
    static void MoveToNode(LeafNode* __restrict apDest, unsigned auiDestPos,
                           LeafNode* __restrict apSrc, unsigned auiSourcePos, unsigned auiCount);

public:
    static void MoveRight(LeafNode* apNode, unsigned auiStart, unsigned auiDest, unsigned auiCount)
    {
        const unsigned uiDelta = auiDest - auiStart;
        if (uiDelta && auiCount) {
            unsigned uiBytes = auiCount * static_cast<unsigned>(sizeof(Entry));
            memmove_s(&apNode->EntryA[auiDest], uiBytes, &apNode->EntryA[auiStart], uiBytes);
        }
    }

    static void MoveLeft(LeafNode* apNode, unsigned auiDest, unsigned auiStart, unsigned auiCount)
    {
        const unsigned uiDelta = auiStart - auiDest;
        if (uiDelta && auiCount) {
            unsigned uiBytes = auiCount * static_cast<unsigned>(sizeof(Entry));
            memmove_s(&apNode->EntryA[auiDest], uiBytes, &apNode->EntryA[auiStart], uiBytes);
        }
    }

    static void ShiftRight(LeafNode* apNode, unsigned auiStart, unsigned auiEnd)
    {
        const unsigned uiCount = auiEnd - auiStart;
        if (uiCount) {
            unsigned uiBytes = uiCount * static_cast<unsigned>(sizeof(Entry));
            memmove_s(apNode->EntryA + auiStart + 1, uiBytes, apNode->EntryA + auiStart, uiBytes);
        }
    }

    static bool BalancedInsert(LeafNode* __restrict apLeaf1, LeafNode* __restrict apLeaf2, LeafNode* __restrict apLeaf3, const Entry& arEntry, unsigned auiPos, typename PageBasics<Key, PageSize>::InteriorNode* __restrict apInteriorNode, unsigned auiInteriorPos, unsigned& arFlag);
};

typedef BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> TextureEntry;
typedef PGFSEDL<TextureEntry, BSResource::ID, 4096> TexturePolicy;

// src: PC_PDB_2019, PGFSEDL sibling 0x141c88ce0; destination first.
// @f4-second-body 0x141cb8040
template<> void TexturePolicy::MoveToNode(LeafNode* __restrict apDest, unsigned auiDestPos,
                                          LeafNode* __restrict apSrc, unsigned auiSourcePos, unsigned auiCount)
{
    if (auiCount) {
        unsigned uiBytes = auiCount * static_cast<unsigned>(sizeof(TextureEntry));
        memcpy_s(&apDest->EntryA[auiDestPos], uiBytes, &apSrc->EntryA[auiSourcePos], uiBytes);
    }
}

template<> bool TexturePolicy::BalancedInsert(LeafNode* __restrict apLeaf1, LeafNode* __restrict apLeaf2, LeafNode* __restrict apLeaf3, const TextureEntry& arEntry, unsigned auiPos, InteriorNode* __restrict apInteriorNode, unsigned auiInteriorPos, unsigned& arFlag)
{
    const unsigned uiLeftCount = apLeaf1 ? QActiveCount(apLeaf1) : eMaxEntries;
    const unsigned uiRightCount = apLeaf2 ? QActiveCount(apLeaf2) : eMaxEntries;
    bool bResult = false;

    if (uiRightCount < eMaxEntries)
    {
        const unsigned uiNewCount = (uiRightCount + eMaxEntries) / 2;
        const unsigned uiMove = eMaxEntries - uiNewCount;
        MoveRight(apLeaf2, 0, uiMove, uiRightCount);
        if (auiPos <= uiNewCount)
        {
            MoveToNode(apLeaf2, 0, apLeaf3, uiNewCount, uiMove);
            ShiftRight(apLeaf3, auiPos, uiNewCount);
            new (&apLeaf3->EntryA[auiPos]) TextureEntry(arEntry);
        }
        else
        {
            const unsigned uiRightPos = auiPos - uiNewCount;
            MoveToNode(apLeaf2, 0, apLeaf3, uiNewCount + 1, uiRightPos - 1);
            new (&apLeaf2->EntryA[uiRightPos - 1]) TextureEntry(arEntry);
            MoveToNode(apLeaf2, uiRightPos, apLeaf3, auiPos, eMaxEntries - auiPos);
        }
        SetActiveCount(apLeaf3, uiNewCount + 1);
        SetActiveCount(apLeaf2, uiMove + uiRightCount);
        apInteriorNode->KeyA[auiInteriorPos] = apLeaf3->EntryA[uiNewCount].QKey();
        arFlag = 2;
        bResult = true;
    }
    else if (uiLeftCount < uiRightCount)
    {
        const unsigned uiNewCount = (uiLeftCount + eMaxEntries) / 2;
        const unsigned uiMove = eMaxEntries - uiNewCount;
        if (uiMove <= auiPos)
        {
            MoveToNode(apLeaf1, uiLeftCount, apLeaf3, 0, uiMove);
            const unsigned uiLeftKeep = auiPos - uiMove;
            MoveLeft(apLeaf3, 0, uiMove, uiLeftKeep);
            new (apLeaf3->EntryA + auiPos - uiMove) TextureEntry(arEntry);
            MoveLeft(apLeaf3, uiLeftKeep + 1, auiPos, eMaxEntries - auiPos);
        }
        else
        {
            MoveToNode(apLeaf1, uiLeftCount, apLeaf3, 0, auiPos);
            unsigned uiInsertPos = uiLeftCount + auiPos;
            unsigned uiRem = uiMove - auiPos;
            new (&apLeaf1->EntryA[uiInsertPos]) TextureEntry(arEntry);
            ++uiInsertPos;
            --uiRem;
            MoveToNode(apLeaf1, uiInsertPos, apLeaf3, auiPos, uiRem);
            MoveLeft(apLeaf3, 0, uiRem + auiPos, uiNewCount + 1);
        }
        SetActiveCount(apLeaf3, uiNewCount + 1);
        SetActiveCount(apLeaf1, uiLeftCount + uiMove);
        apInteriorNode->KeyA[auiInteriorPos - 1] = apLeaf1->EntryA[uiLeftCount + uiMove - 1].QKey();
        arFlag = 1;
        bResult = true;
    }
    else
    {
        arFlag = 0;
    }
    return bResult;
}
} // namespace BSBTreeFile
}   // namespace f4m_141cb4540
