// src/f4staging/f4blk_141b70000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSFixedString.h"

// @f4 0x141b703c0
namespace f4m_141b703c0 {
class BSFixedString { void* pData; public: BSFixedString(const BSFixedString&); };
namespace BSResource {
class StreamBase
{
public:
    unsigned int uiTotalSize, uiFlags;
    StreamBase(unsigned int totalSize) : uiTotalSize(totalSize), uiFlags(0) {}
    virtual ~StreamBase();
    void IncRefCount()
    {
        long old = static_cast<long>(uiFlags), before;
        do { before=old;old=_InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags),before+0x1000,before); } while(old!=before);
    }
};
class Stream : public StreamBase { public: Stream(unsigned int totalSize) : StreamBase(totalSize) {} virtual ~Stream(); };
}
struct BSTSmartPointerIntrusiveRefCount {};
template<class T,class Policy> class BSTSmartPointer
{
public:
    T* pPtr;
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr) {if(other.pPtr)other.pPtr->IncRefCount();}
};
namespace BSResource { namespace Archive2 {
class ReaderStream : public Stream
{
    struct StandardContext;
    struct PlatformContext;
    BSTSmartPointer<Stream,BSTSmartPointerIntrusiveRefCount> spSource;
    union {StandardContext* pStandardCtx;PlatformContext* pPlatformCtx;};
    const unsigned __int64 StartOffset;
    BSFixedString Name;
    unsigned int CurrentRelativeOffset, CompressedSize, UncompressedSize, Flags;
public:
    ReaderStream(const BSTSmartPointer<Stream,BSTSmartPointerIntrusiveRefCount>& arspSource,unsigned __int64 aStartOffset,unsigned int aCompressedSize,unsigned int aUncompressedSize,const BSFixedString& arName,bool abPlatformStream,bool abEmbeddedName,unsigned char aDataFileIndex);
    virtual ~ReaderStream();
};
// src: PC_PDB_2019 0x141b703c0
ReaderStream::ReaderStream(const BSTSmartPointer<Stream,BSTSmartPointerIntrusiveRefCount>& arspSource,unsigned __int64 aStartOffset,unsigned int aCompressedSize,unsigned int aUncompressedSize,const BSFixedString& arName,bool abPlatformStream,bool abEmbeddedName,unsigned char aDataFileIndex)
    : Stream(aUncompressedSize ? aUncompressedSize : aCompressedSize), spSource(arspSource), pStandardCtx(0), StartOffset(aStartOffset), Name(arName), CurrentRelativeOffset(0), CompressedSize(aCompressedSize), UncompressedSize(aUncompressedSize)
{
    Flags=(aCompressedSize ? (abPlatformStream ? 0x200 : 0x100) : 0) | (abEmbeddedName ? 0x2000 : 0) | aDataFileIndex;
}
}}
}   // namespace f4m_141b703c0

// @f4 0x141b709d0
namespace f4m_141b709d0 {
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() : ptr(0) {}
    BSTSmartPointer(const BSTSmartPointer& rhs) : ptr(rhs.ptr) {
        if (rhs.ptr) rhs.ptr->IncRef();
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs) {
        if (ptr != rhs.ptr) {
            T* old = ptr;
            ptr = rhs.ptr;
            if (ptr) ptr->IncRef();
            if (old) old->DecRef();
        }
        return *this;
    }
    ~BSTSmartPointer() { if (ptr) ptr->DecRef(); }
    __forceinline void reset() {
        if (ptr) {
            BSTSmartPointer old;
            old.ptr = ptr;
            ptr = 0;
        }
    }
    const BSTSmartPointer& operator=(T*);
};
extern void FUN_141b41d70(BSFixedString*, const BSFixedString&);
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    unsigned writer, readers;
};
namespace BSResource {
enum ErrorCode { EC_UNSUPPORTED = 8 };
class AsyncStream;
typedef BSTSmartPointer<AsyncStream> AsyncPtr;
class StreamBase {
public:
    virtual ~StreamBase();
    virtual ErrorCode DoOpen();
    virtual void DoClose();
    virtual unsigned long long DoGetKey() const;
    virtual ErrorCode DoGetInfo(void*);
    unsigned uiTotalSize;
    long uiFlags;
    StreamBase(unsigned size) : uiTotalSize(size), uiFlags(0) {}
    void IncRef() {
        long value = uiFlags, old;
        do {
            old = value;
            value = _InterlockedCompareExchange(&uiFlags, old + 0x1000, old);
        } while (value != old);
    }
    void DecRef() {
        long value = uiFlags, old, next;
        do {
            old = value;
            next = old - 0x1000;
            value = _InterlockedCompareExchange(&uiFlags, next, old);
        } while (value != old);
        if (!(next & 0xfffff000)) delete this;
    }
};
class __declspec(novtable) AsyncStream : public StreamBase {
public:
    virtual void DoClone(AsyncPtr&) const;
    unsigned uiMinPacketSize;
    AsyncStream(unsigned size, unsigned minPacketSize) : StreamBase(size), uiMinPacketSize(minPacketSize) {}
};
namespace SDirectory2 {
struct ArchiveTable {
    char directory[0x830];
    AsyncPtr asyncDataFiles[256];
    char otherStreams[0x1c30 - 0x1030];
    unsigned dataFileCount;
    char directoryState[0x24];
    BSReadWriteLock lock;
};
struct Cursor {
    struct PagePtr { void* pager; void* page; };
    PagePtr Pages[16];
    unsigned Positions[16];
    unsigned uiDepth;
    char searchState[0x2c];
    ArchiveTable* pPager;
    void Clear() {
        unsigned depth = uiDepth;
        if (depth) {
            --depth;
            do {
                Pages[depth].page = 0;
                Positions[depth] = 0;
            } while (depth--);
            uiDepth = 0;
        }
    }
};
class ThreadCursor { public: Cursor* GetCursor(); };
}
extern SDirectory2::ThreadCursor* DAT_145c05ff0;
namespace Archive2 {
class AsyncReaderStream : public AsyncStream {
public:
    virtual ~AsyncReaderStream();
    AsyncPtr spSource;
    struct PacketAlignedBuffer;
    unsigned long long StartOffset;
    PacketAlignedBuffer* pCurrentBuffer;
    BSFixedString Name;
    static void* operator new(size_t bytes) throw() {
        return MemoryManager::Instance().Allocate(bytes, 0, false);
    }
    AsyncReaderStream(const AsyncPtr& root, unsigned long long offset, unsigned size, const BSFixedString& name)
        : AsyncStream(size, root.ptr->uiMinPacketSize), spSource(root), StartOffset(offset), pCurrentBuffer(0) {
        FUN_141b41d70(&Name, name);
    }
};
class ReaderStream : public StreamBase {
    void* spSource;
    void* pStandardCtx;
    unsigned long long StartOffset;
    BSFixedString Name;
    unsigned CurrentRelativeOffset, CompressedSize, UncompressedSize, Flags;
    virtual ErrorCode DoCreateAsync(AsyncPtr& arspResult) const;
};
// src: PC_PDB_2019 0x141b709d0
ErrorCode ReaderStream::DoCreateAsync(AsyncPtr& arspResult) const
{
    if (!CompressedSize && UncompressedSize > 0) {
        AsyncPtr spasyncRoot;
        AsyncPtr source;
        SDirectory2::Cursor* cursor = DAT_145c05ff0->GetCursor();
        cursor->pPager->lock.LockForRead();
        unsigned index = static_cast<unsigned char>(Flags);
        if (index < cursor->pPager->dataFileCount)
            source = cursor->pPager->asyncDataFiles[index];
        cursor->Clear();
        cursor->pPager->lock.UnlockRead();
        source.ptr->DoClone(spasyncRoot);
        if (spasyncRoot.ptr)
            arspResult = new AsyncReaderStream(spasyncRoot, StartOffset, UncompressedSize, Name);
        else
            arspResult.reset();
    } else {
        arspResult.reset();
    }
    return EC_UNSUPPORTED;
}
}
}
}   // namespace f4m_141b709d0
