// src/f4staging/f4blk_141cb0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x141cb99e0
namespace f4m_141cb99e0 {
// src: PDB 1.10.155 (the read-lock policy: its two static members)
template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

// src: PC_PDB_2019 (BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>; the policy's Acquire and
// Release go through the stream's own reference count)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr) { apPtr->IncRef(); }
    static void Release(T* apPtr)
    {
        if (apPtr->DecRef() == 0)
            delete apPtr;
    }
};

template <class T, template <class> class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pOld = pPtr;
        if (arOther.pPtr != pOld)
        {
            pPtr = arOther.pPtr;
            if (pPtr)
                RefManager<T>::Acquire(pPtr);
            if (pOld)
                RefManager<T>::Release(pOld);
        }
        return *this;
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager<T>::Release(pPtr);
    }

    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace BSResource
{
    enum ErrorCode
    {
        RE_NONE = 0,
        RE_UNSUPPORTED = 8  // src: reasoned name (the code PrefetchAt returns for a stream flagged in bit 0)
    };

    // src: PDB 1.10.155 (BSResource::ID: file, extension and directory hashes)
    struct ID
    {
        unsigned int uiFile;
        unsigned int uiExt;
        unsigned int uiDir;
    };

    struct Info;

    // src: reasoned names (the stream keeps its reference count in the upper 20 bits of its flags word, as in the
    // verified IncRef of 0x141b93840)
    class StreamBase
    {
    public:
        virtual ~StreamBase();
        virtual ErrorCode DoOpen() = 0;
        virtual void DoClose() = 0;
        virtual unsigned __int64 DoGetKey() const;
        virtual ErrorCode DoGetInfo(Info& arInfo);

        void IncRef()
        {
            unsigned int uiExpected = uiFlags;
            unsigned int uiOld;
            do
            {
                uiOld = uiExpected;
                uiExpected = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiOld + 0x1000, uiOld);
            } while (uiExpected != uiOld);
        }

        unsigned int DecRef()
        {
            unsigned int uiExpected = uiFlags;
            unsigned int uiOld;
            unsigned int uiNew;
            do
            {
                uiOld = uiExpected;
                uiNew = uiOld - 0x1000;
                uiExpected = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiNew, uiOld);
            } while (uiExpected != uiOld);
            return uiNew & 0xFFFFF000;
        }

        unsigned int uiTotalSize;
        unsigned int uiFlags;
    };

    class Stream : public StreamBase
    {
    public:
        virtual void DoClone(BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arspClone) const;
        virtual ErrorCode DoRead(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& aruiRead) const;
        virtual ErrorCode DoReadAt(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned __int64& aruiRead) const;
        virtual ErrorCode DoWrite(const void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& aruiWritten) const;
        virtual ErrorCode DoSeek(__int64 aiOffset, int aeWhence, unsigned __int64& aruiPos) const;
        virtual ErrorCode DoSetEndOfStream();
        virtual ErrorCode DoPrefetchAt(unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned int auiPriority) const;

        ErrorCode PrefetchAt(unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned int auiPriority) const
        {
            if (uiFlags & 1)
                return RE_UNSUPPORTED;
            return DoPrefetchAt(auiBytes, auiPos, auiPriority);
        }
    };
}

namespace BSGraphics
{
    // src: reasoned layout (8 bytes: NativeDesc<TextureHeader> puts ChunkA at +0x18; its members are not used here)
    struct TextureHeader
    {
        unsigned __int64 uiData;
    };
}

namespace BSTextureStreamer
{
    // src: PC_PDB_2019 (TextureDescHeader, the base of NativeDesc); PDB 1.10.155 (its member names)
    struct TextureDescHeader
    {
        BSResource::ID ID;
        unsigned char ucDataFileIndex;
        unsigned char ucChunkCount;
        unsigned short usChunkOffset;
    };

    // src: PC_PDB_2019 (ChunkDesc, 24 bytes: ChunkA is ChunkDesc[4], 96 bytes); PDB 1.10.155 (its member names)
    struct ChunkDesc
    {
        unsigned __int64 uiDataFileOffset;
        unsigned int uiSize;
        unsigned int uiUncompressedSize;
        unsigned short usMipFirst;
        unsigned short usMipLast;
        unsigned int uiPadding;
    };

    // src: PC_PDB_2019 (NativeDesc<TextureHeader>: Info +0x10, ChunkA +0x18, StreamName +0x78)
    template <class T>
    struct NativeDesc : public TextureDescHeader
    {
        T Info;
        ChunkDesc ChunkA[4];
        BSFixedString StreamName;
    };

    // src: PC_PDB_2019 (Manager::Pg at +0x98db8, 8 bytes before Tr; members not used here)
    struct Pager
    {
        void* pUnknown;
    };
}

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>: the kit's allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int QSize() const { return size; }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

namespace BSTextureIndex
{
    // src: reasoned layout (only the data-file array at +0x20 is used here)
    template <class TPager, class THeader>
    class Index
    {
    public:
        char pad00[0x20];
        BSTArray<BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> > DataFileA;
    };
}

namespace BSTextureStreamer
{
    // src: PC_PDB_2019 (BSTextureStreamer::Manager: StreamArrayLock +0x98db0, Pg +0x98db8, Tr +0x98dc0; the bases and the
    // request queues before them are left as one gap)
    class Manager
    {
    public:
        bool RequestPrefetch(const NativeDesc<BSGraphics::TextureHeader>& arDesc, unsigned int auiMinLOD, unsigned int auiPriority);

        char pad00[0x98db0];
        BSReadWriteLock StreamArrayLock;
        Pager Pg;
        BSTextureIndex::Index<Pager, BSGraphics::TextureHeader> Tr;
    };
}

// src: PC_PDB_2019 0x141cb99e0
bool BSTextureStreamer::Manager::RequestPrefetch(const NativeDesc<BSGraphics::TextureHeader>& arDesc, unsigned int auiMinLOD, unsigned int auiPriority)
{
    unsigned __int64 uiOffset = 0;
    unsigned int uiSize = 0;
    unsigned int uiChunk = 0;
    const unsigned int uiChunkCount = arDesc.ucChunkCount;
    while (arDesc.ChunkA[uiChunk].usMipLast < auiMinLOD && uiChunk < uiChunkCount)
        ++uiChunk;
    if (uiChunk < uiChunkCount)
    {
        uiOffset = arDesc.ChunkA[uiChunk].uiDataFileOffset;
        uiSize = arDesc.ChunkA[uiChunk].uiSize;
        for (++uiChunk; uiChunk < uiChunkCount; ++uiChunk)
            uiSize += arDesc.ChunkA[uiChunk].uiSize;
    }

    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLock(StreamArrayLock);
    // Q14: one bool tested twice (copy, then call): the game materializes the index test once (setb) and branches on it;
    // a single if block folds the bool and leaves 5 rows, and an inline out-parameter lookup helper 1 (the sum's lea order)
    bool bValid = arDesc.ucDataFileIndex < Tr.DataFileA.QSize();
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;
    if (bValid)
        spStream = Tr.DataFileA[arDesc.ucDataFileIndex];
    if (bValid)
        spStream->PrefetchAt(uiSize, uiOffset, auiPriority);
    return true;
}
}   // namespace f4m_141cb99e0

// @f4 0x141cb9b80
namespace f4m_141cb9b80 {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    const char* pString;
};

namespace BSResource
{
    struct FileID
    {
        uint32_t uiFile;  // 0x0
        uint32_t uiExt;   // 0x4
    };

    struct ID : FileID
    {
        uint32_t uiDir;   // 0x8
    };
}

namespace BSGraphics
{
    struct TextureHeader
    {
        TextureHeader() : uiData(0) {}
        uint64_t uiData;  // 0x0
    };
}

namespace BSTextureStreamer
{
    struct TextureDescHeader
    {
        TextureDescHeader() { memset(this, 0, sizeof(*this)); }
        ~TextureDescHeader() {}

        uint32_t uiField0;      // 0x0
        uint32_t uiField4;      // 0x4
        uint32_t uiField8;      // 0x8
        uint8_t ucFlags;        // 0xc
        uint8_t ucChunkCount;   // 0xd
        uint16_t usChunkOffset; // 0xe
    };

    struct ChunkDesc
    {
        ChunkDesc() : uiOffset(0), uiPacked(0), uiUnpacked(0), usMipFirst(0), usMipLast(0) {}
        ~ChunkDesc() {}

        uint64_t uiOffset;    // 0x0
        uint32_t uiPacked;    // 0x8
        uint32_t uiUnpacked;  // 0xc
        uint16_t usMipFirst;  // 0x10
        uint16_t usMipLast;   // 0x12
    };

    template <class T>
    struct NativeDesc : TextureDescHeader
    {
        NativeDesc() { usChunkOffset = offsetof(NativeDesc, Chunks); }

        T Header;                 // 0x10
        ChunkDesc Chunks[4];      // 0x18
        BSFixedString StreamName; // 0x78
    };

    class Manager
    {
    public:
        bool GetDesc(const BSResource::ID& arID, NativeDesc<BSGraphics::TextureHeader>& arDesc);
        bool RequestPrefetch(const NativeDesc<BSGraphics::TextureHeader>& arDesc, unsigned int auiMinLOD, unsigned int auiPriority);
        bool RequestPrefetch(const BSResource::ID& arID, unsigned int auiMinLOD, unsigned int auiPriority);
    };

    // src: PC_PDB_2019 0x141cb9b80
    bool Manager::RequestPrefetch(const BSResource::ID& arID, unsigned int auiMinLOD, unsigned int auiPriority)
    {
        NativeDesc<BSGraphics::TextureHeader> desc;
        bool bResult = GetDesc(arID, desc);
        if (bResult)
            bResult = RequestPrefetch(desc, auiMinLOD, auiPriority);
        return bResult;
    }
}
}   // namespace f4m_141cb9b80
