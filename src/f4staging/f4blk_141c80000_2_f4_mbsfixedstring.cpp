// src/f4staging/f4blk_141c80000_2_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141c82570
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_141c82570 {
// BatchRequest of the static tri-shape database's queued handles: for every id the iterator yields, it looks the id
// up in the database's B-tree index, copies the entry found, prefetches the byte ranges of each directory's stream in
// merged runs, acquires the entry from the resource database, queues it with the streamer and keeps a handle to it.
#define BSFIXEDSTRING_SPECIAL_MEMBERS

namespace BSResource
{
enum ErrorCode
{
    EC_NONE = 0,
    EC_QUEUE = 1,
    EC_PENDING = 6,
    EC_INVALID = 8
};

struct FileID
{
    FileID() : uiFile(0), uiExt(0) {}

    uint64_t QKey() const { return (uint64_t)uiExt << 32 | uiFile; }

    uint32_t uiFile;
    uint32_t uiExt;
};

struct ID : public FileID
{
    ID() : uiDir(0) {}

    uint32_t uiDir;
};

// An ID as stored in an index page.
struct PageKey
{
    uint64_t QKey() const { return (uint64_t)uiExt << 32 | uiFile; }

    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

inline bool operator==(const ID& arLeft, const PageKey& arRight)
{
    bool bSameDir = arLeft.uiDir == arRight.uiDir;
    bool bSameFile = ((uint64_t)arLeft.uiExt << 32 | arLeft.uiFile) == ((uint64_t)arRight.uiExt << 32 | arRight.uiFile);
    return bSameDir & bSameFile;
}

inline bool operator<(const ID& arLeft, const PageKey& arRight)
{
    bool bSameDir = arLeft.uiDir == arRight.uiDir;
    bool bLess = (((uint64_t)arLeft.uiExt << 32 | arLeft.uiFile) < ((uint64_t)arRight.uiExt << 32 | arRight.uiFile)) & bSameDir;
    return bLess | (arLeft.uiDir < arRight.uiDir);
}

// The stream a database reads from: the count word holds the references in steps of 0x1000 and flags below.
class Stream
{
public:
    virtual ~Stream();
    virtual void DoOpen();
    virtual void DoClose();
    virtual void DoGetKey();
    virtual void DoGetInfo();
    virtual void DoClone();
    virtual void DoRead();
    virtual void DoReadAt();
    virtual void DoWrite();
    virtual void DoSeek();
    virtual void DoSetEndOfStream();
    virtual void DoPrefetchAt(uint64_t auiBytes, uint64_t auiOffset, uint32_t auiPriority);

    uint32_t uiTotalSize;
    uint32_t iFlags;
};

struct EntryBase
{
    ID Name;
    long uiRefCount;
};
}

struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(BSResource::Stream* apStream)
    {
        uint32_t uiCount = apStream->iFlags;
        uint32_t uiOld;
        do
        {
            uiOld = uiCount;
            uiCount = _InterlockedCompareExchange((long*)&apStream->iFlags, uiOld + 0x1000, uiOld);
        } while (uiCount != uiOld);
    }

    static void Release(BSResource::Stream* apStream)
    {
        uint32_t uiCount = apStream->iFlags;
        uint32_t uiOld;
        uint32_t uiNew;
        do
        {
            uiOld = uiCount;
            uiNew = uiOld - 0x1000;
            uiCount = _InterlockedCompareExchange((long*)&apStream->iFlags, uiNew, uiOld);
        } while (uiCount != uiOld);
        if ((uiNew & 0xfffff000) == 0)
            delete apStream;
    }
};

template <class T, class TRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        if (pObject)
            TRefCount::Release(pObject);
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arPointer);   // out of line

    T* pObject;
};

typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> StreamPointer;

namespace BSResource
{
class EntryDBBaseUtil
{
public:
    static bool ReleaseEntryAction(EntryBase* apEntry);
    static ErrorCode RequestUserCreateAction(EntryBase* apEntry, const StreamPointer& arStream);
};
}

namespace BSStaticTriShapeDB
{
struct CpuBuffer;

struct DBTraits
{
    struct ArgsType
    {
        uint64_t VertexDesc;
        uint32_t uiBaseOffset;
        uint32_t uiVertexCount;
        uint32_t uiIndexCount;
        bool bCreateSRV;
    };
};

typedef BSResource::EntryBase Entry;

class EntryQueue
{
public:
    void FUN_140005140(Entry* apEntry);   // EntryQueue<Entry<CpuBuffer*, CArgs>>::Push

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

class EntryBucketQueue
{
public:
    void Push(Entry* apEntry, unsigned int auiOffset)
    {
        unsigned int uiBucket = uiStep + auiOffset;
        Buckets[uiBucket % 512].FUN_140005140(apEntry);
    }

    EntryQueue Buckets[512];
    volatile unsigned int uiStep;   // Q14: volatile ring-buffer step prevents folding (x + 511) % 512 into dec
};

class REntryCache
{
public:
    Entry* FUN_141c845a0(const BSResource::ID& arID, void (*apFunctor)(const Entry&));   // REntryCache<...>::Acquire<void(const Entry&)>

    uint64_t uiStorageA[0x480b0];
};

void DAT_141c8b150(const Entry& arEntry);   // the entry-creation callback the cache calls

class EntryDBBase : public BSResource::EntryDBBaseUtil
{
public:
    BSResource::ErrorCode FUN_141c8bd40(const char* apName, Entry* apEntry, unsigned int auiPriority, const DBTraits::ArgsType& arArgs);

    uint64_t unk000;
    uint32_t uiPrefetchFlags;
    uint32_t unk00c;
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    REntryCache Cache;
};

class EntryDB
{
public:
    void Release(Entry* apEntry)
    {
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(apEntry))
            ReleaseQueue.Push(apEntry, 511);
    }

    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
    EntryDBBase Base;
    EntryBucketQueue ReleaseQueue;
};
}

extern BSStaticTriShapeDB::EntryDB* DAT_1438ccfd8;

namespace BSStaticTriShapeDB
{
class HandleType
{
public:
    HandleType() : pEntry(0) {}
    HandleType(HandleType&& arHandle) : pEntry(arHandle.pEntry) { arHandle.pEntry = 0; }
    ~HandleType()
    {
        Entry* pOld = pEntry;
        if (pOld)
            Release(pOld);
    }
    void operator=(Entry* apEntry)
    {
        if (apEntry != pEntry)
        {
            Entry* pOldEntry = pEntry;
            pEntry = apEntry;
            Release(pOldEntry);
        }
    }
    void Reset()
    {
        if (pEntry)
        {
            Entry* pOldEntry = pEntry;
            pEntry = 0;
            Release(pOldEntry);
        }
    }
    static void Release(Entry* apEntry)
    {
        if (apEntry)
            DAT_1438ccfd8->Release(apEntry);
    }

    Entry* pEntry;
};

struct HandleEntry
{
    HandleEntry(HandleType&& arHandle, BSFixedString&& arName) : Handle(static_cast<HandleType&&>(arHandle)), Name(static_cast<BSFixedString&&>(arName)), uiNextBusy(0xffffffff) {}

    HandleType Handle;
    BSFixedString Name;
    uint32_t uiNextBusy;
};

class HandleAllocator
{
public:
    void* QBuffer() { return uiUsingInternalBuffer ? static_cast<void*>(Buffer.InternalA) : Buffer.pExternal; }

    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[48];
        void* pExternal;
    } Buffer;
};

class HandleArray : public HandleAllocator, public BSTArrayBase
{
public:
    HandleEntry& operator[](uint32_t auiIndex) { return static_cast<HandleEntry*>(QBuffer())[auiIndex]; }
    uint32_t FUN_141c88ab0(HandleEntry&& arEntry);   // BSTArray<HandleEntry, BSTSmallArrayHeapAllocator<48>>::Add
};

// One 4 KB page of the index file: an internal node's keys and children, or a leaf's entries; the top bit of the
// count marks a leaf.
struct IndexEntry
{
    BSResource::PageKey Name;
    uint32_t uiBaseOffset;
    BSResource::Stream* pStream;
    uint64_t VertexDesc;
    uint32_t uiVertexCount;
    uint32_t uiIndexCount;
};

union Page;

struct InternalPage
{
    BSResource::PageKey KeysA[204];
    Page* ChildrenA[205];
    uint32_t unkff8;
    uint32_t uiCount;
};

struct LeafPage
{
    IndexEntry EntriesA[102];
    uint32_t unkff0;
    uint32_t unkff4;
    uint32_t unkff8;
    uint32_t uiCount;
};

union Page
{
    InternalPage Internal;
    LeafPage Leaf;
};

// BSBTreeFile::PGFSEDL<Index::Entry, BSResource::ID, 4096>::Search: the position of the id in a leaf page
bool FUN_141c8cd40(const Page* apLeaf, const BSResource::ID& arID, uint32_t& aruiIndex);

class Index
{
public:
    struct Entry
    {
        BSResource::ID Name;
        uint32_t uiBaseOffset;
        StreamPointer spStream;
        uint64_t VertexDesc;
        uint32_t uiVertexCount;
        uint32_t uiIndexCount;
    };

    // The page pointer of the B-tree file.
    struct PagePtr
    {
        PagePtr() : pV(0) {}
        PagePtr(Page* apPage) : pV(apPage) {}

        Page* pV;
    };

    struct PageEntry
    {
        PageEntry() : pPage(0), uiPageID(0) {}

        PagePtr pPage;
        uint64_t uiPageID;
    };

    struct Cursor
    {
        Cursor() : uiDepth(0) { memset(uiPosA, 0, sizeof(uiPosA)); }

        PageEntry PageA[3];
        uint32_t uiPosA[3];
        uint32_t uiDepth;
    };

    struct CursorWithEntry : public Cursor
    {
        Entry E;
    };

    uint64_t unk00;
    Page* pRoot;
    uint64_t uiRootID;
    uint32_t unk18;
    uint32_t uiDepth;
    BSReadWriteLock Lock;
};

class Manager
{
public:
    uint64_t unk00;
    uint64_t unk08;
    Index Registry;
};
}

extern BSStaticTriShapeDB::Manager* DAT_145c0c418;

namespace BSStaticTriShapeDB
{
class Reader : public Index::CursorWithEntry
{
public:
    Reader() : pIndex(&DAT_145c0c418->Registry) { pIndex->Lock.LockForRead(); }
    ~Reader()
    {
        if (uiDepth)
        {
            uint32_t uiLevel = uiDepth - 1;
            do
            {
                PageA[uiLevel].uiPageID = 0;
                uiPosA[uiLevel] = 0;
            } while (uiLevel--);
            uiDepth = 0;
        }
        pIndex->Lock.UnlockRead();
    }

    // The cursor stands on an entry: it reached the leaf level and its position is inside the leaf.
    // Q14: the leaf page and position are handed back for the entry copy that follows
    bool QValid(Page*& arpLeaf, uint32_t& aruiPos) const
    {
        const uint32_t uiLevels = pIndex->uiDepth;
        if (uiDepth != uiLevels)
            return false;
        arpLeaf = PageA[uiLevels - 1].pPage.pV;
        aruiPos = uiPosA[uiLevels - 1];
        return aruiPos < (arpLeaf->Leaf.uiCount & 0x7fffffff);
    }

    Index* pIndex;
};

class IBatchRequestIter
{
public:
    virtual bool Next(BSResource::ID& arID) = 0;
};

class QueuedHandles
{
public:
    void BatchRequest(IBatchRequestIter& aIter, bool abCreateSRV);
    // Q14: helper ensures the default BSFixedString temporary is built before the null check
    __forceinline void AddEntry(HandleType& arHandle, bool abBusy, BSFixedString&& arName = BSFixedString()) { if (arHandle.pEntry) { const uint32_t uiIndex = HandlesA.FUN_141c88ab0(HandleEntry(static_cast<HandleType&&>(arHandle), static_cast<BSFixedString&&>(arName))); if (abBusy) { ++uiBusyCount; HandlesA[uiIndex].uiNextBusy = uiBusyList; uiBusyList = uiIndex; } } }

    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
    uint8_t ucPriority;
    uint64_t unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70;
    uint32_t uiBusyCount;
    uint32_t unk7c;
    uint64_t unk80;
    HandleArray HandlesA;
    uint32_t uiBusyList;
    uint32_t unkcc;
};

// src: PC_PDB_2019 0x141c82570
void QueuedHandles::BatchRequest(IBatchRequestIter& aIter, bool abCreateSRV)
{
    Reader rdr;
    BSResource::ID id;
    HandleType handle;
    uint32_t uiStart = 0;
    uint32_t uiEnd = 0;
    uint32_t uiPrefetchDir = 0;
    StreamPointer spPrefetch;
    uint32_t uiPriority = (uint32_t)ucPriority << 8 | DAT_1438ccfd8->Base.uiPrefetchFlags;
    while (aIter.Next(id))
    {
        Index* pIndex = rdr.pIndex;   // Q14: the index read once per id for the walk down the tree
        uint32_t uiLevel = 0;
        bool bFound = false;
        if (rdr.PageA[0].pPage.pV != pIndex->pRoot)
        {
            rdr.PageA[0].pPage.pV = pIndex->pRoot;
            rdr.PageA[0].uiPageID = pIndex->uiRootID;
        }
        do
        {
            Page* pPage = rdr.PageA[uiLevel].pPage.pV;
            Page* pInternal = (pPage->Internal.uiCount & 0x80000000) ? 0 : pPage;   // Q14: null for a leaf page, tested next
            if (pInternal)
            {
                uint32_t uiLow = 0;
                uint32_t uiHigh = pInternal->Internal.uiCount;
                if (uiLow < uiHigh)
                do
                {
                    uint32_t uiMid = (uiHigh + uiLow) >> 1;
                    const BSResource::PageKey& rKey = pInternal->Internal.KeysA[uiMid];
                    if (id == rKey)
                    {
                        uiHigh = uiMid;
                        break;
                    }
                    if (id < rKey)
                        uiHigh = uiMid;
                    else
                        uiLow = uiMid + 1;
                } while (uiLow < uiHigh);
                rdr.uiPosA[uiLevel] = uiHigh;
                ++uiLevel;
                Page* pChild = pInternal->Internal.ChildrenA[uiHigh];
                if (rdr.PageA[uiLevel].uiPageID != (uint64_t)pChild)
                {
                    rdr.PageA[uiLevel].pPage.pV = pChild;
                    rdr.PageA[uiLevel].uiPageID = (uint64_t)pInternal->Internal.ChildrenA[uiHigh];
                }
            }
            else
            {
                bFound = FUN_141c8cd40(pPage, id, rdr.uiPosA[uiLevel]);
                ++uiLevel;
            }
        } while (uiLevel < pIndex->uiDepth);
        rdr.uiDepth = uiLevel;
        Page* pLeaf;
        uint32_t uiPos;
        if (!bFound || !rdr.QValid(pLeaf, uiPos))
            continue;

        const IndexEntry& rSource = pLeaf->Leaf.EntriesA[uiPos];
        rdr.E.Name.uiDir = rSource.Name.uiDir;
        uint64_t uiKey = (uint64_t)rSource.Name.uiExt << 32 | rSource.Name.uiFile;
        rdr.E.Name.uiFile = (uint32_t)uiKey;
        rdr.E.Name.uiExt = (uint32_t)(uiKey >> 32);
        rdr.E.spStream = reinterpret_cast<const StreamPointer&>(rSource.pStream);   // Q14: the page stores the smart pointer's word
        rdr.E.uiBaseOffset = rSource.uiBaseOffset;
        rdr.E.VertexDesc = rSource.VertexDesc;
        rdr.E.uiVertexCount = rSource.uiVertexCount;
        rdr.E.uiIndexCount = rSource.uiIndexCount;

        uint32_t uiOffset = id.uiFile + rdr.E.uiBaseOffset;
        uint32_t uiNewStart = uiOffset >> 16;
        uint32_t uiNewEnd = ((uint32_t)((rdr.E.VertexDesc << 2) & 0x3c) * rdr.E.uiVertexCount + 0xffff + uiOffset + rdr.E.uiIndexCount * 2) >> 16;   // Q14: 64-bit shift before 32-bit mask
        if (id.uiDir != uiPrefetchDir)
        {
            if (uiStart && uiEnd && !(spPrefetch.pObject->iFlags & 1))
                spPrefetch.pObject->DoPrefetchAt((uint64_t)(uiEnd - uiStart) << 16, (uint64_t)uiStart << 16, uiPriority);
            uiPrefetchDir = id.uiDir;
            uiStart = uiNewStart;
            uiEnd = uiNewEnd;
            // Q14: the smart pointer's assignment, inlined at this site (the game calls it out of line above)
            BSResource::Stream* pNew = rdr.E.spStream.pObject;
            if (pNew != spPrefetch.pObject)
            {
                BSResource::Stream* pOld = spPrefetch.pObject;
                spPrefetch.pObject = pNew;
                if (pNew)
                    BSTSmartPointerIntrusiveRefCount::Acquire(pNew);
                if (pOld)
                    BSTSmartPointerIntrusiveRefCount::Release(pOld);
            }
        }

        DBTraits::ArgsType args;
        args.VertexDesc = rdr.E.VertexDesc;
        args.uiVertexCount = rdr.E.uiVertexCount;
        args.uiIndexCount = rdr.E.uiIndexCount;
        args.bCreateSRV = abCreateSRV;
        args.uiBaseOffset = uiOffset;
        BSResource::ErrorCode eResult = BSResource::EC_INVALID;
        EntryDBBase* pDB = &DAT_1438ccfd8->Base;
        const uint8_t ucQueuePriority = ucPriority;   // Q14: the queue priority read before the cache lookup
        Entry* pEntry = pDB->Cache.FUN_141c845a0(id, DAT_141c8b150);
        if (pEntry)
        {
            if (handle.pEntry == pEntry)
                handle.Reset();
            eResult = BSResource::EntryDBBaseUtil::RequestUserCreateAction(pEntry, rdr.E.spStream);
            if (eResult == BSResource::EC_QUEUE)
            {
                _InterlockedIncrement(&pEntry->uiRefCount);
                eResult = pDB->FUN_141c8bd40(0, pEntry, ucQueuePriority, args);
            }
        }
        handle = pEntry;

        if (eResult == BSResource::EC_PENDING)
        {
            if (uiEnd + uiStart)   // Q14: end first, as the original adds them
            {
                if ((uiNewStart >= uiStart && uiNewStart <= uiEnd) || (uiNewEnd >= uiStart && uiNewEnd <= uiEnd) || (uiStart >= uiNewStart && uiStart <= uiNewEnd) || (uiEnd >= uiNewStart && uiEnd <= uiNewEnd))
                {
                    uiStart = uiNewStart < uiStart ? uiNewStart : uiStart;
                    uiEnd = uiNewEnd > uiEnd ? uiNewEnd : uiEnd;
                }
                else
                {
                    if (!(spPrefetch.pObject->iFlags & 1))
                        spPrefetch.pObject->DoPrefetchAt((uint64_t)(uiEnd - uiStart) << 16, (uint64_t)uiStart << 16, uiPriority);
                    uiEnd = uiNewEnd;
                    uiStart = uiNewStart;
                }
            }
            else
            {
                uiStart = uiNewStart;
                uiEnd = uiNewEnd;
            }
            AddEntry(handle, true);
        }
        else
            AddEntry(handle, false);
    }
    if (uiPrefetchDir && uiStart && uiEnd && !(spPrefetch.pObject->iFlags & 1))
        spPrefetch.pObject->DoPrefetchAt((uint64_t)(uiEnd - uiStart) << 16, (uint64_t)uiStart << 16, uiPriority);
}
}
}   // namespace f4m_141c82570
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
