// src/f4staging/f4blk_141ce0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include <intrin.h>

// @f4 0x141ce9050
namespace f4m_141ce9050 {
struct TextureDevice;
struct TextureSource;
struct MasterTexture;
struct TextureArray;

struct TextureLock
{
    uint32_t threadId;
    uint32_t depth;
};

struct TextureCopyContext
{
    TextureSource* source;
    MasterTexture* destination;
    TextureArray* array;
};

struct MasterTexture
{
    uint8_t& Format()
    {
        return reinterpret_cast<uint8_t*>(this)[0x3d];
    }
};

extern TextureDevice DAT_1461e0900;
void FUN_141b109b0(TextureLock* lock);
void FUN_141b10c00(TextureLock* lock);
MasterTexture* FUN_141d0fdf0(TextureDevice* device, TextureSource* source, uint32_t layers);
bool FUN_141d363a0(TextureDevice* device, MasterTexture* texture);
int32_t FUN_141ce7480(TextureArray* array, const void* key, const TextureCopyContext& copy);

struct TextureArrayTail
{
    TextureLock lock;
    uint32_t layerCount;
};

struct TextureLockGuard
{
    TextureLock* lock;

    void Enter(TextureLock* target)
    {
        lock = target;
        FUN_141b109b0(lock);
    }

    void Leave()
    {
        if (lock)
        {
            FUN_141b10c00(lock);
        }
    }
};

struct TextureArray
{
    const void* vtable;
    uint32_t referenceCount;
    const char* name;
    uint32_t flags;
    void* rendererData;
    void* sourceData;
    void* streamingData;
    MasterTexture* master;
    uint8_t masterFormat;

    TextureArrayTail& ArrayState()
    {
        return *reinterpret_cast<TextureArrayTail*>(reinterpret_cast<char*>(this) + 0x190);
    }

    int32_t FUN_141ce9050(const void* key, TextureSource* source);
};

int32_t TextureArray::FUN_141ce9050(const void* key, TextureSource* source)
{
    TextureLockGuard guard;
    guard.Enter(&ArrayState().lock);
    MasterTexture* texture = master;
    if (!texture)
    {
        texture = FUN_141d0fdf0(&DAT_1461e0900, source, ArrayState().layerCount);
        master = texture;
        if (FUN_141d363a0(&DAT_1461e0900, texture))
        {
            flags |= 0x40;
        }
        else
        {
            flags &= ~0x40u;
        }
        masterFormat = texture->Format();
    }
    TextureCopyContext copy = { source, texture, this };
    int32_t result = FUN_141ce7480(this, key, copy);
    guard.Leave();
    return result;
}
}   // namespace f4m_141ce9050

// @f4 0x141ce9120
namespace f4m_141ce9120 {
// Shared layout names follow the 1.10.155 symbols.
namespace BSResource
{
struct FileID
{
    unsigned int uiFile;
    unsigned int uiExt;
};

struct ID : FileID
{
    unsigned int uiDir;
};
}

namespace BSGraphics
{
struct TextureHeader
{
    union
    {
        unsigned __int64 ui64;
        struct
        {
            unsigned short uiHeight;
            unsigned short uiWidth;
            unsigned char uiMipCount;
            unsigned char uiFormat;
            unsigned char uiFlags;
            unsigned char uiTilemode;
        };
    };
};

struct Texture
{
    void* pSRView;
    void* pTexture2D;
    void* pUAView;
    void* pStreamData;
    void* pRequestEventToWait;
    TextureHeader Header;
    unsigned int PendingRequests;
    unsigned int uiRefCount;
    unsigned int uiCreationFrame;
    unsigned char uiMinLOD;
    unsigned char uiDegradeLevel;
    unsigned char usDesiredDegradeLevel;
    unsigned char usFlags;
};
}

struct BSTextureStreamer
{
struct TextureDescHeader
{
    BSResource::ID ID;
    unsigned char ucDataFileIndex;
    unsigned char ucChunkCount;
    unsigned short usChunkOffset;
};

struct ChunkDesc
{
    unsigned __int64 uiDataFileOffset;
    unsigned int uiSize;
    unsigned int uiUncompressedSize;
    unsigned short usMipFirst;
    unsigned short usMipLast;
    unsigned int uiPadding;
};

struct NativeDesc : TextureDescHeader
{
    BSGraphics::TextureHeader Info;
    ChunkDesc ChunkA[4];
    BSFixedString StreamName;
};
};

struct BSTextureArray
{
struct MasterTexture
{
    struct PhysicalEntry
    {
        PhysicalEntry* pLeft;
        PhysicalEntry* pRight;
        unsigned int uiPinCount;
        unsigned int uiVirtualIndex;
        volatile unsigned int uiReadComplete;
    };

    unsigned char padToFlags[0x18];
    unsigned int uiFlags;
    unsigned char padToRenderer[0x1c];
    BSGraphics::Texture* pRendererTexture;
    unsigned char DesiredDegradeLevel;
    unsigned char SavedDegradeLevel;
    unsigned char m_bIsDDX : 1;
    unsigned char m_bIsSRGB : 1;
    unsigned char padToPhysicalEntries[0x12d];
    PhysicalEntry* PhysicalEntryA;
    unsigned char padToTotalEntry[0x20];
    unsigned int uiTotalEntry;
};
};

extern "C" unsigned char DAT_1461e0900[];

void FUN_141b41ca0(BSFixedString* streamName);
void FUN_141b41e60(BSFixedString* streamName);
void FUN_141caeb30(BSTextureStreamer::ChunkDesc* chunk);
void FUN_141caeb80(BSTextureStreamer::ChunkDesc* chunk);
void FUN_141caebc0(BSTextureStreamer::TextureDescHeader* desc, unsigned short usChunkOffset);
void FUN_141caec10(BSTextureStreamer::TextureDescHeader* desc);
bool FUN_141caee70(const BSResource::ID* arID, BSTextureStreamer::NativeDesc* desc);
bool FUN_141caf070(BSTextureArray::MasterTexture* master, BSTextureStreamer::NativeDesc* desc, unsigned short uiSlice, int a4, volatile unsigned int* puiReadComplete);
BSGraphics::Texture* FUN_141d0fee0(void* renderer, BSGraphics::TextureHeader* info, unsigned int uiTotalEntry);
void FUN_141d14d00(BSGraphics::TextureHeader* info, unsigned char isSRGB);
bool FUN_141d363a0(void* renderer, BSGraphics::Texture* texture);

// BSTextureArray::MasterTexture::AddDataToPhysicalEntry  // src: PDB 1.10.155
unsigned int FUN_141ce9120(BSTextureArray::MasterTexture* master, const BSResource::ID* arID, BSTextureArray::MasterTexture::PhysicalEntry* apEntry)
{
    BSTextureStreamer::NativeDesc desc;
    FUN_141caebc0(&desc, 0);
    desc.Info.ui64 = 0;

    BSTextureStreamer::ChunkDesc* chunk = desc.ChunkA;
    int initCount = 3;
    do
    {
        FUN_141caeb30(chunk);
        ++chunk;
    } while (--initCount >= 0);

    FUN_141b41ca0(&desc.StreamName);
    desc.usChunkOffset = 24;

    unsigned int uiSlice = 0xFFFFFFFF;
    if (FUN_141caee70(arID, &desc))
    {
        FUN_141d14d00(&desc.Info, master->m_bIsSRGB);
        if (master->pRendererTexture == nullptr)
        {
            BSGraphics::Texture* texture = FUN_141d0fee0(DAT_1461e0900, &desc.Info, master->uiTotalEntry);
            if (texture != nullptr)
            {
                master->pRendererTexture = texture;
                if (FUN_141d363a0(DAT_1461e0900, texture))
                    master->uiFlags |= 0x40;
                else
                    master->uiFlags &= ~0x40;
                master->DesiredDegradeLevel = texture->uiDegradeLevel;
            }
        }
        apEntry->uiReadComplete = 0;
        if (FUN_141caf070(master, &desc, (unsigned short)(((char*)apEntry - (char*)master->PhysicalEntryA) >> 5), 0, &apEntry->uiReadComplete))
            uiSlice = (unsigned short)(((char*)apEntry - (char*)master->PhysicalEntryA) >> 5);
    }

    FUN_141b41e60(&desc.StreamName);
    BSTextureStreamer::ChunkDesc* chunkEnd = desc.ChunkA + 4;
    int destroyCount = 3;
    do
    {
        --chunkEnd;
        FUN_141caeb80(chunkEnd);
    } while (--destroyCount >= 0);
    FUN_141caec10(&desc);
    return uiSlice;
}
}   // namespace f4m_141ce9120

// @f4 0x141ce9350
namespace f4m_141ce9350 {
struct BSTextureArray_MasterTexture;  // BSTextureArray::MasterTexture
class ScrapHeap;

// BSTArray<BSTextureArray::MasterTexture*, BSScrapArrayAllocator>
struct BSTextureArray_MasterTexturePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTextureArray_MasterTexturePtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTextureArray_MasterTexture*));
}
}   // namespace f4m_141ce9350

// @f4 0x141ce9390
namespace f4m_141ce9390 {
struct BSTextureArray_MasterTexture;  // BSTextureArray::MasterTexture

// BSTArray<BSTextureArray::MasterTexture*, BSTArrayHeapAllocator>
struct BSTextureArray_MasterTexturePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTextureArray_MasterTexturePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTextureArray_MasterTexture*));
}
}   // namespace f4m_141ce9390

// @f4 0x141ce93d0
namespace f4m_141ce93d0 {
struct BSTextureArray_MasterTexture_VirtualToPhysicalEntry;  // BSTextureArray::MasterTexture::VirtualToPhysicalEntry

// BSTArray<BSTextureArray::MasterTexture::VirtualToPhysicalEntry, BSTArrayHeapAllocator>
struct BSTextureArray_MasterTexture_VirtualToPhysicalEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTextureArray_MasterTexture_VirtualToPhysicalEntryArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BSTextureArray::MasterTexture::VirtualToPhysicalEntry) */);
}
}   // namespace f4m_141ce93d0

// @f4 0x141ce9410
namespace f4m_141ce9410 {
struct NiPointerBSTextureArray_MasterTexture;  // NiPointer<BSTextureArray::MasterTexture>

// BSTArray<NiPointer<BSTextureArray::MasterTexture>, BSTArrayHeapAllocator>
struct NiPointerBSTextureArray_MasterTextureArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSTextureArray_MasterTextureArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSTextureArray::MasterTexture>) */);
}
}   // namespace f4m_141ce9410

// @f4 0x141ce94e0
namespace f4m_141ce94e0 {
// src: PC_PDB_2019 0x141ce94e0
namespace BSTextureArray {
class MasterTexture;

struct Info {
    unsigned int uiWidth;
    unsigned int uiHeight;
    unsigned int uiFormat;
    unsigned int uiUserKey;

    Info(const Info& arOther)
        : uiWidth(arOther.uiWidth),
          uiHeight(arOther.uiHeight),
          uiFormat(arOther.uiFormat),
          uiUserKey(arOther.uiUserKey) {}
};

namespace MasterTextureDB {
struct Entry {
    Info Key;
    MasterTexture* pValue;
};
}
}

namespace BSBTreeFile {
template<class Key, int PageSize>
struct PageBasics {
    struct InteriorNode {
        enum {
            eMaxKeys = (PageSize - sizeof(unsigned int) - sizeof(unsigned __int64)) /
                       (sizeof(Key) + sizeof(unsigned __int64))
        };
        Key KeyA[eMaxKeys];
        unsigned __int64 uiPageIndexA[eMaxKeys + 1];
    };

    static unsigned int* QFlagsAddr(void* apPage) {
        return static_cast<unsigned int*>(apPage) + PageSize / sizeof(unsigned int) - 1;
    }

    static const unsigned int* QFlagsAddr(const void* apPage) {
        return static_cast<const unsigned int*>(apPage) + PageSize / sizeof(unsigned int) - 1;
    }
};

template<class Entry, class Key, int PageSize>
struct PGFSEDL : public PageBasics<Key, PageSize> {
    enum {
        eMaxEntries = ((PageSize - sizeof(unsigned int)) / sizeof(Entry)) & ~1u
    };

    struct LeafNode {
        Entry EntryA[eMaxEntries];
    };

    static unsigned int QActiveCount(const LeafNode* apNode) {
        return *PageBasics<Key, PageSize>::QFlagsAddr(apNode) & 0x7fffffffu;
    }

    static void SetActiveCount(LeafNode* apNode, unsigned int auiCount) {
        *PageBasics<Key, PageSize>::QFlagsAddr(apNode) = auiCount | 0x80000000u;
    }

    static void MoveToNode(LeafNode* __restrict apDest, unsigned int auiDestPos,
                           LeafNode* __restrict apSrc, unsigned int auiSourcePos,
                           unsigned int auiCount) {
        if (auiCount) {
            unsigned int uiBytes = auiCount * static_cast<unsigned int>(sizeof(Entry));
            memcpy_s(&apDest->EntryA[auiDestPos], uiBytes, &apSrc->EntryA[auiSourcePos], uiBytes);
        }
    }

    static void MoveRight(LeafNode* apNode, unsigned int auiStart, unsigned int auiDest,
                          unsigned int auiCount) {
        const unsigned int uiDelta = auiDest - auiStart;
        if (uiDelta && auiCount) {
            unsigned int uiBytes = auiCount * static_cast<unsigned int>(sizeof(Entry));
            memmove_s(&apNode->EntryA[auiDest], uiBytes, &apNode->EntryA[auiStart], uiBytes);
        }
    }

    static void MoveLeft(LeafNode* apNode, unsigned int auiDest, unsigned int auiStart,
                         unsigned int auiCount) {
        const unsigned int uiDelta = auiStart - auiDest;
        if (uiDelta && auiCount) {
            unsigned int uiBytes = auiCount * static_cast<unsigned int>(sizeof(Entry));
            memmove_s(&apNode->EntryA[auiDest], uiBytes, &apNode->EntryA[auiStart], uiBytes);
        }
    }

    static void ShiftRight(LeafNode* apNode, unsigned int auiStart, unsigned int auiEnd) {
        const unsigned int uiCount = auiEnd - auiStart;
        if (uiCount) {
            unsigned int uiBytes = uiCount * static_cast<unsigned int>(sizeof(Entry));
            memmove_s(apNode->EntryA + auiStart + 1, uiBytes, apNode->EntryA + auiStart, uiBytes);
        }
    }

    static bool BalancedInsert(LeafNode* __restrict apLeft, LeafNode* __restrict apRight,
                               LeafNode* __restrict apNode, const Entry& arEntry,
                               unsigned int auiPos,
                               typename PageBasics<Key, PageSize>::InteriorNode* __restrict apParent,
                               unsigned int auiParentPos, unsigned int& aruiDirtyFlags);
};

// src: PC_PDB_2019 0x141ce94e0
template<>
bool PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>::BalancedInsert(
    LeafNode* __restrict apLeft, LeafNode* __restrict apRight, LeafNode* __restrict apNode,
    const BSTextureArray::MasterTextureDB::Entry& arEntry, unsigned int auiPos,
    PageBasics<BSTextureArray::Info, 2048>::InteriorNode* __restrict apParent,
    unsigned int auiParentPos, unsigned int& aruiDirtyFlags) {
    unsigned int uiLeftCount = apLeft ? QActiveCount(apLeft) : eMaxEntries;
    unsigned int uiRightCount = apRight ? QActiveCount(apRight) : eMaxEntries;
    bool bResult = false;

    if (uiRightCount < eMaxEntries) {
        const unsigned int uiNewCount = (uiRightCount + eMaxEntries) / 2;
        const unsigned int uiMove = eMaxEntries - uiNewCount;
        MoveRight(apRight, 0, uiMove, uiRightCount);
        if (auiPos <= uiNewCount) {
            MoveToNode(apRight, 0, apNode, uiNewCount, uiMove);
            ShiftRight(apNode, auiPos, uiNewCount);
            new (&apNode->EntryA[auiPos]) BSTextureArray::MasterTextureDB::Entry(arEntry);
        } else {
            const unsigned int uiRightPos = auiPos - uiNewCount;
            MoveToNode(apRight, 0, apNode, uiNewCount + 1, uiRightPos - 1);
            new (&apRight->EntryA[uiRightPos - 1]) BSTextureArray::MasterTextureDB::Entry(arEntry);
            MoveToNode(apRight, uiRightPos, apNode, auiPos, eMaxEntries - auiPos);
        }
        SetActiveCount(apNode, uiNewCount + 1);
        SetActiveCount(apRight, uiRightCount + uiMove);
        apParent->KeyA[auiParentPos] = apNode->EntryA[uiNewCount].Key;
        aruiDirtyFlags = 2;
        bResult = true;
    } else if (uiLeftCount < uiRightCount) {
        const unsigned int uiNewCount = (uiLeftCount + eMaxEntries) / 2;
        const unsigned int uiMove = eMaxEntries - uiNewCount;
        if (uiMove <= auiPos) {
            MoveToNode(apLeft, uiLeftCount, apNode, 0, uiMove);
            const unsigned int uiLeftKeep = auiPos - uiMove;
            MoveLeft(apNode, 0, uiMove, uiLeftKeep);
            new (apNode->EntryA + auiPos - uiMove) BSTextureArray::MasterTextureDB::Entry(arEntry);
            MoveLeft(apNode, uiLeftKeep + 1, auiPos, eMaxEntries - auiPos);
        } else {
            MoveToNode(apLeft, uiLeftCount, apNode, 0, auiPos);
            unsigned int uiInsertPos = uiLeftCount + auiPos;
            unsigned int uiRem = uiMove - auiPos;
            new (&apLeft->EntryA[uiInsertPos]) BSTextureArray::MasterTextureDB::Entry(arEntry);
            ++uiInsertPos;
            --uiRem;
            MoveToNode(apLeft, uiInsertPos, apNode, auiPos, uiRem);
            MoveLeft(apNode, 0, uiRem + auiPos, uiNewCount + 1);
        }
        SetActiveCount(apNode, uiNewCount + 1);
        SetActiveCount(apLeft, uiLeftCount + uiMove);
        apParent->KeyA[auiParentPos - 1] = apLeft->EntryA[uiLeftCount + uiMove - 1].Key;
        aruiDirtyFlags = 1;
        bResult = true;
    } else {
        aruiDirtyFlags = 0;
    }
    return bResult;
}
}
}   // namespace f4m_141ce94e0

// @f4 0x141ce9940
namespace f4m_141ce9940 {
namespace BSResource {

struct FileID {
    unsigned int uiFile;
    unsigned int uiExt;
};

struct ID : public FileID {
    unsigned int uiDir;

    ID& operator=(const ID& r) {
        uiDir = r.uiDir;
        unsigned long long v = (static_cast<unsigned long long>(r.uiExt) << 32) | r.uiFile;
        uiFile = static_cast<unsigned int>(v);
        uiExt = static_cast<unsigned int>(v >> 32);
        return *this;
    }
};

} // namespace BSResource

namespace BSTextureArray {
class MasterTexture {
public:
    struct IDToVirtualEntry {
        BSResource::ID key;
        unsigned int uiVirtualIndex;
        IDToVirtualEntry(const IDToVirtualEntry& r) {
            key.uiFile = r.key.uiFile;
            key.uiExt = r.key.uiExt;
            key.uiDir = r.key.uiDir;
            uiVirtualIndex = r.uiVirtualIndex;
        }
    };
};
} // namespace BSTextureArray

namespace BSBTreeFile {

template<class TKey, unsigned int PageSize>
struct PageBasics {
    struct InteriorNode {
        TKey keys[200];
    };
};

template<class TEntry, class TKey, unsigned int PageSize>
struct PGFSEDL : public PageBasics<TKey, PageSize> {
    enum {
        MAX_ENTRIES = ((PageSize - 4) / sizeof(TEntry)) & ~1u
    };

    struct LeafNode {
        TEntry entries[MAX_ENTRIES];
        unsigned char pad[PageSize - 4 - sizeof(TEntry) * MAX_ENTRIES];
        unsigned int uiCount;
    };

    static bool BalancedInsert(
        LeafNode* __restrict apLeft,
        LeafNode* __restrict apRight,
        LeafNode* __restrict apNode,
        const TEntry& arEntry,
        unsigned int auiInsertIdx,
        typename PageBasics<TKey, PageSize>::InteriorNode* __restrict apParent,
        unsigned int auiParentChildIdx,
        unsigned int& aruiDirtyMask);
};

template<class TEntry, class TKey, unsigned int PageSize>
bool PGFSEDL<TEntry, TKey, PageSize>::BalancedInsert(
    LeafNode* __restrict apLeft,
    LeafNode* __restrict apRight,
    LeafNode* __restrict apNode,
    const TEntry& arEntry,
    unsigned int auiInsertIdx,
    typename PageBasics<TKey, PageSize>::InteriorNode* __restrict apParent,
    unsigned int auiParentChildIdx,
    unsigned int& aruiDirtyMask)
{
    const unsigned int uiEntrySize = static_cast<unsigned int>(sizeof(TEntry));
    unsigned int uiLeftCount = apLeft ? (apLeft->uiCount & 0x7fffffffu) : static_cast<unsigned int>(MAX_ENTRIES);
    unsigned int uiRightCount = apRight ? (apRight->uiCount & 0x7fffffffu) : static_cast<unsigned int>(MAX_ENTRIES);

    bool bSuccess = false;
    if (uiRightCount < MAX_ENTRIES) {
        unsigned int uiSplit = (uiRightCount + MAX_ENTRIES) >> 1;
        unsigned int uiShift = MAX_ENTRIES - uiSplit;
        if (uiShift != 0 && uiRightCount != 0) {
            unsigned int uiBytes = uiRightCount * uiEntrySize;
            memmove_s(&apRight->entries[uiShift], uiBytes, &apRight->entries[0], uiBytes);
        }

        if (auiInsertIdx <= uiSplit) {
            if (uiShift != 0) {
                unsigned int uiBytes = uiShift * uiEntrySize;
                memcpy_s(&apRight->entries[0], uiBytes, &apNode->entries[uiSplit], uiBytes);
            }
            unsigned int uiMove = uiSplit - auiInsertIdx;
            if (uiMove != 0) {
                unsigned int uiBytes = uiMove * uiEntrySize;
                memmove_s(&apNode->entries[auiInsertIdx] + 1, uiBytes, &apNode->entries[auiInsertIdx], uiBytes);
            }
            new (&apNode->entries[auiInsertIdx]) TEntry(arEntry);
        } else {
            unsigned int uiRightIdx = auiInsertIdx - uiSplit;
            unsigned int uiBefore = uiRightIdx - 1;
            if (uiBefore != 0) {
                unsigned int uiBytes = uiBefore * uiEntrySize;
                memcpy_s(&apRight->entries[0], uiBytes, &apNode->entries[uiSplit + 1], uiBytes);
            }
            new (&apRight->entries[uiRightIdx - 1]) TEntry(arEntry);
            unsigned int uiAfter = MAX_ENTRIES - auiInsertIdx;
            if (uiAfter != 0) {
                unsigned int uiBytes = uiAfter * uiEntrySize;
                memcpy_s(&apRight->entries[uiRightIdx], uiBytes, &apNode->entries[auiInsertIdx], uiBytes);
            }
        }

        apNode->uiCount = (uiSplit + 1) | 0x80000000u;
        apRight->uiCount = (uiShift + uiRightCount) | 0x80000000u;
        apParent->keys[auiParentChildIdx] = apNode->entries[uiSplit].key;
        aruiDirtyMask = 2;
        bSuccess = true;
    } else if (uiLeftCount < uiRightCount) {
        unsigned int uiNewNodeCount = (uiLeftCount + MAX_ENTRIES) >> 1;
        unsigned int uiMoveToLeft = MAX_ENTRIES - uiNewNodeCount;

        if (uiMoveToLeft <= auiInsertIdx) {
            if (uiMoveToLeft != 0) {
                unsigned int uiBytes = uiMoveToLeft * uiEntrySize;
                memcpy_s(&apLeft->entries[uiLeftCount], uiBytes, &apNode->entries[0], uiBytes);
            }
            unsigned int uiLocalIdx = auiInsertIdx - uiMoveToLeft;
            if (uiMoveToLeft != 0 && uiLocalIdx != 0) {
                unsigned int uiBytes = uiLocalIdx * uiEntrySize;
                memmove_s(&apNode->entries[0], uiBytes, &apNode->entries[uiMoveToLeft], uiBytes);
            }
            new (apNode->entries + auiInsertIdx - uiMoveToLeft) TEntry(arEntry);
            unsigned int uiTail = MAX_ENTRIES - auiInsertIdx;
            unsigned int uiDst = uiLocalIdx + 1;
            if (auiInsertIdx != uiDst && uiTail != 0) {
                unsigned int uiBytes = uiTail * uiEntrySize;
                memmove_s(&apNode->entries[uiDst], uiBytes, &apNode->entries[auiInsertIdx], uiBytes);
            }
        } else {
            if (auiInsertIdx != 0) {
                unsigned int uiBytes = auiInsertIdx * uiEntrySize;
                memcpy_s(&apLeft->entries[uiLeftCount], uiBytes, &apNode->entries[0], uiBytes);
            }
            unsigned int uiLeftInsert = uiLeftCount + auiInsertIdx;
            unsigned int uiRem = uiMoveToLeft - auiInsertIdx;
            new (&apLeft->entries[uiLeftInsert]) TEntry(arEntry);
            --uiRem;
            if (uiRem != 0) {
                unsigned int uiBytes = uiRem * uiEntrySize;
                memcpy_s(&apLeft->entries[uiLeftInsert + 1], uiBytes, &apNode->entries[auiInsertIdx], uiBytes);
            }
            unsigned int uiSrcOff = uiRem + auiInsertIdx;
            unsigned int uiKeep = uiNewNodeCount + 1;
            if (uiSrcOff != 0 && uiKeep != 0) {
                unsigned int uiBytes = uiKeep * uiEntrySize;
                memmove_s(&apNode->entries[0], uiBytes, &apNode->entries[uiSrcOff], uiBytes);
            }
        }

        unsigned int uiNewLeftCount = uiMoveToLeft + uiLeftCount;
        apNode->uiCount = (uiNewNodeCount + 1) | 0x80000000u;
        apLeft->uiCount = uiNewLeftCount | 0x80000000u;
        apParent->keys[auiParentChildIdx - 1] = apLeft->entries[uiNewLeftCount - 1].key;
        aruiDirtyMask = 1;
        bSuccess = true;
    } else {
        aruiDirtyMask = 0;
    }
    return bSuccess;
}

template bool PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>::BalancedInsert(
    LeafNode* __restrict, LeafNode* __restrict, LeafNode* __restrict,
    const BSTextureArray::MasterTexture::IDToVirtualEntry&, unsigned int,
    PageBasics<BSResource::ID, 2048>::InteriorNode* __restrict, unsigned int, unsigned int&);

} // namespace BSBTreeFile
}   // namespace f4m_141ce9940

// @f4 0x141ce9da0
namespace f4m_141ce9da0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_141ce9da0(bool enable);
};

void NiCamera::FUN_141ce9da0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_141ce9da0

// @f4 0x141ce9dd0
namespace f4m_141ce9dd0 {
struct BSTextureArray_MasterTexture;  // BSTextureArray::MasterTexture

// BSTArray<BSTextureArray::MasterTexture*, BSTArrayHeapAllocator>
struct BSTextureArray_MasterTexturePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTextureArray_MasterTexturePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141ce9dd0

// @f4 0x141ce9e00
namespace f4m_141ce9e00 {
struct BSTextureArray_MasterTexture_VirtualToPhysicalEntry;  // BSTextureArray::MasterTexture::VirtualToPhysicalEntry

// BSTArray<BSTextureArray::MasterTexture::VirtualToPhysicalEntry, BSTArrayHeapAllocator>
struct BSTextureArray_MasterTexture_VirtualToPhysicalEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTextureArray_MasterTexture_VirtualToPhysicalEntryArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141ce9e00

// @f4 0x141ce9e30
namespace f4m_141ce9e30 {
struct RefBase_141ce9e30 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_141ce9e30 {
    RefBase_141ce9e30* obj;
};
struct Elem16_141ce9e30 {
    RefBase_141ce9e30* obj;
    uint64_t unk08;
};

struct ScrapArr_141ce9e30 {
    Elem8_141ce9e30* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_141ce9e30(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_141ce9e30::FUN_141ce9e30(bool freeMem) {
    Elem8_141ce9e30* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            FUN_141b111f0();
        }
        size = 0;
    }
}
}   // namespace f4m_141ce9e30
