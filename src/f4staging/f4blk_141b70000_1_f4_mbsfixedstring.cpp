// src/f4staging/f4blk_141b70000_1_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

// @f4 0x141b71b00
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_141b71b00 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141b71b00 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and layout names of the stand-in types; untouched ranges are gaps named by their offset)

class BSEventFlag;

// src: PDB 1.10.155 (enumeration, the enumerators used here)
enum MEM_CONTEXT
{
    MC_FILE_SYSTEM = 9
};

// src: PDB 1.10.155 (thread-local memory context at TLS offset 0x9c0, no shared-map name)
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

// src: PDB 1.10.155 (class AutoMemContext: constructor, destructor, Enter, Leave, iOldMemContext)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
        : iOldMemContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = memContext;
    }
    ~AutoMemContext() { Leave(); }
    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = memContext;
    }
    void Leave() { DAT_146a8c9c0 = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

namespace BSStringPool
{
    // src: PDB 1.10.155 (class Entry, only as declared here)
    class Entry;
}

// src: PDB 1.10.155 (class BSFixedString, from the shared header)

template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T0, template <class> class T1> class BSTSmartPointer;

namespace BSResource
{
    // src: PDB 1.10.155 (enumerations, the enumerators)
    enum ErrorCode
    {
        EC_NONE = 0,
        EC_NOT_EXIST = 1,
        EC_INVALID_PATH = 2,
        EC_FILE_ERROR = 3,
        EC_INVALID_TYPE = 4,
        EC_MEMORY_ERROR = 5,
        EC_BUSY = 6,
        EC_INVALID_PARAM = 7,
        EC_UNSUPPORTED = 8
    };

    enum SeekMode
    {
        SM_SET = 0,
        SM_CUR = 1,
        SM_END = 2
    };

    class AsyncStream;
    class ICacheDriveOp;
    class LocationTraverser;
    struct Info;
    class Stream;
    class StreamBase;

    // src: PDB 1.10.155 (struct FileID, base, members, the size, 0x8)
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    // src: PDB 1.10.155 (struct ID, base FileID, member, the size, 0xc)
    struct ID : public FileID
    {
        unsigned int uiDir;
    };
}

namespace BSResource
{
    // src: PDB 1.10.155 (class, members, the destructor, virtual slots 1 to 4, IncRef and DecRef, the size, 0x10)
    class StreamBase
    {
    public:
        StreamBase(const BSResource::StreamBase& arRhs);
        StreamBase(unsigned int auiTotalSize, bool abWritable) : uiTotalSize(auiTotalSize), uiFlags(abWritable ? 1 : 0) {}
        StreamBase();
        const BSResource::StreamBase& operator=(const BSResource::StreamBase&);

        virtual ~StreamBase();
        virtual BSResource::ErrorCode DoOpen() = 0;
        virtual void DoClose() = 0;
        virtual unsigned __int64 DoGetKey() const;
        virtual BSResource::ErrorCode DoGetInfo(BSResource::Info&);

        unsigned int IncRef()
        {
            unsigned int uiOldFlags = uiFlags;
            unsigned int uiNewFlags;
            unsigned int uiActualFlags;
            unsigned int uiExpectedFlags;
            do
            {
                uiExpectedFlags = uiOldFlags;
                uiNewFlags = uiExpectedFlags + 0x1000;
                uiActualFlags = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiNewFlags, uiExpectedFlags);
                uiOldFlags = uiActualFlags;
            } while (uiActualFlags != uiExpectedFlags);
            return uiNewFlags & 0xfffff000;
        }

        unsigned int DecRef()
        {
            unsigned int uiOldFlags = uiFlags;
            unsigned int uiNewFlags;
            unsigned int uiActualFlags;
            unsigned int uiExpectedFlags;
            do
            {
                uiExpectedFlags = uiOldFlags;
                uiNewFlags = uiExpectedFlags - 0x1000;
                uiActualFlags = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiNewFlags, uiExpectedFlags);
                uiOldFlags = uiActualFlags;
            } while (uiActualFlags != uiExpectedFlags);
            return uiNewFlags & 0xfffff000;
        }

        unsigned int uiTotalSize;
        unsigned int uiFlags;
    };
}

// src: PDB 1.10.155 (class template, Acquire and Release over the packed reference count of StreamBase)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && (apPtr->DecRef() & 0xfffff000) == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template, from its instance BSTSmartPointer<BSResource::Stream,
// BSTSmartPointerIntrusiveRefCount>, the constructors, the destructor, the assignment from a plain
// pointer, members at their offsets, the size, 0x8)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) { RefCountPolicy<T>::Acquire(aRhs.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        if (aRhs.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = RefCountPolicy<T>::Acquire(aRhs.pPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(T* apPtr);

    T* pPtr;
};

namespace BSResource
{
    // src: PDB 1.10.155 (class, base, the destructor, the constructors, virtual slots 5 to 19, the size, 0x10)
    class Stream : public BSResource::StreamBase
    {
    public:
        Stream(const BSResource::Stream& arRhs);
        Stream(unsigned int auiTotalSize, bool abWritable) : StreamBase(auiTotalSize, abWritable) {}
        Stream();
        const BSResource::Stream& operator=(const BSResource::Stream&);

        virtual ~Stream();
        virtual void DoClone(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual BSResource::ErrorCode DoRead(void*, unsigned __int64, unsigned __int64&) const = 0;
        virtual BSResource::ErrorCode DoReadAt(void*, unsigned __int64, unsigned __int64, unsigned __int64&) const;
        virtual BSResource::ErrorCode DoWrite(const void*, unsigned __int64, unsigned __int64&) const = 0;
        virtual BSResource::ErrorCode DoSeek(__int64, BSResource::SeekMode, unsigned __int64&) const = 0;
        virtual BSResource::ErrorCode DoSetEndOfStream();
        virtual BSResource::ErrorCode DoPrefetchAt(unsigned __int64, unsigned __int64, unsigned int) const;
        virtual BSResource::ErrorCode DoStartTaggedPrioritizedRead(void*, unsigned __int64, unsigned __int64, unsigned int, volatile unsigned int*, unsigned int&, BSEventFlag*) const;
        virtual BSResource::ErrorCode DoWaitTags(volatile unsigned int*, unsigned int, BSEventFlag*) const;
        virtual BSResource::ErrorCode DoPrefetchAll(unsigned int) const;
        virtual bool DoGetName(BSFixedString& arResult) const;
        virtual BSResource::ErrorCode DoCreateAsync(BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount>&) const;
        virtual bool DoQTaggedPrioritizedReadSupported() const;
        virtual BSResource::ErrorCode DoCreateOp(BSTSmartPointer<BSResource::ICacheDriveOp, BSTSmartPointerIntrusiveRefCount>&, const char*) const;
        virtual bool DoGetIsFromArchive() const;
    };

    // src: PDB 1.10.155 (class, the destructor, virtual slots, CreateStream, member, the size, 0x10)
    class Location
    {
    public:
        Location(const BSResource::Location& arRhs);
        Location();
        const BSResource::Location& operator=(const BSResource::Location&);

        virtual ~Location();
        virtual BSResource::ErrorCode DoMount();
        virtual void DoUnmount();
        virtual BSResource::ErrorCode DoCreateStream(const char* apPath, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arpResult, BSResource::Location*& arpLocation, bool abWritable, BSResource::LocationTraverser* apTraverser) = 0;
        virtual BSResource::ErrorCode DoCreateAsyncStream(const char* apPath, BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount>& arpResult, BSResource::Location*& arpLocation, bool abWritable, BSResource::LocationTraverser* apTraverser);
        virtual BSResource::ErrorCode DoTraversePrefix(const char* apPath, BSResource::LocationTraverser& arTraverser) = 0;
        virtual BSResource::ErrorCode DoGetInfo(const char* apPath, BSResource::Info& arInfo, BSResource::LocationTraverser* apTraverser);
        virtual BSResource::ErrorCode DoGetInfo(const char* apPath, BSResource::Info& arInfo, BSResource::Location*& arpLocation);
        virtual BSResource::ErrorCode DoDelete(const char* apPath);
        virtual const char* DoGetName() const;
        virtual unsigned int DoQBufferHint() const;
        virtual unsigned int DoGetMinimumAsyncPacketSize() const;

        // src: PDB 1.10.155 (CreateStream)
        BSResource::ErrorCode CreateStream(const char* apPath, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arpResult, bool abWritable, BSResource::LocationTraverser* apTraverser)
        {
            BSResource::Location* pdummy = 0;
            if (apPath)
                return DoCreateStream(apPath, arpResult, pdummy, abWritable, apTraverser);
            return BSResource::EC_INVALID_PATH;
        }

        bool bMounted;
    };
}

namespace BSResource { namespace Archive2
{
    // src: PDB 1.10.155 (base, the destructor, the constructors, the overrides declared, members at their
    // offsets, static members, the size, 0x40)
    class ReaderStream : public BSResource::Stream
    {
    public:
        class PlatformContext;
        struct StandardContext;

        ReaderStream();
        ReaderStream(const BSResource::Archive2::ReaderStream& arRhs);
        inline ReaderStream(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspSource, unsigned __int64 aStartOffset, unsigned int aCompressedSize, unsigned int aUncompressedSize, const BSFixedString& arName, bool abPlatformStream, bool abEmbeddedName, unsigned char aDataFileIndex)
            : Stream(aUncompressedSize ? aUncompressedSize : aCompressedSize, false),
              spSource(arspSource),
              pStandardCtx(0),
              StartOffset(aStartOffset),
              Name(arName),
              CurrentRelativeOffset(0),
              CompressedSize(aCompressedSize),
              UncompressedSize(aUncompressedSize),
              Flags(aDataFileIndex | (abEmbeddedName ? EmbeddedNameC : 0) | (aCompressedSize ? (abPlatformStream ? CompressedPlatformC : CompressedStandardC) : 0))
        {
        }
        const BSResource::Archive2::ReaderStream& operator=(const BSResource::Archive2::ReaderStream&);
        static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
        static void operator delete(void* apPtr) { MemoryManager::Instance().Deallocate(apPtr, false); }

        virtual ~ReaderStream();
        virtual BSResource::ErrorCode DoOpen();
        virtual void DoClose();
        virtual void DoClone(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspResult) const;
        virtual BSResource::ErrorCode DoRead(void* apBuffer, unsigned __int64 aBytes, unsigned __int64& arRead) const;
        virtual BSResource::ErrorCode DoWrite(const void*, unsigned __int64, unsigned __int64&) const;
        virtual BSResource::ErrorCode DoSeek(__int64 aOffset, BSResource::SeekMode aeWhence, unsigned __int64& arPos) const;
        virtual BSResource::ErrorCode DoPrefetchAll(unsigned int aPriority) const;
        virtual bool DoGetName(BSFixedString& arResult) const;
        virtual BSResource::ErrorCode DoCreateAsync(BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount>&) const;
        virtual unsigned __int64 DoGetKey() const;
        virtual bool DoGetIsFromArchive() const;

        static const unsigned int DataFileIndexMaskC;
        static const unsigned int CompressedStandardC = 1 << 8;
        static const unsigned int CompressedPlatformC = 1 << 9;
        static const unsigned int CompressedC;
        static const unsigned int CtxInFullReadC;
        static const unsigned int CtxInScrapHeapC;
        static const unsigned int CtxMultiplexedC;
        static const unsigned int EmbeddedNameC = 1 << 13;

        BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spSource;
        union
        {
            BSResource::Archive2::ReaderStream::StandardContext* pStandardCtx;
            BSResource::Archive2::ReaderStream::PlatformContext* pPlatformCtx;
        };
        const unsigned __int64 StartOffset;
        BSFixedString Name;
        unsigned int CurrentRelativeOffset;
        unsigned int CompressedSize;
        unsigned int UncompressedSize;
        unsigned int Flags;
    };

    // src: PDB 1.10.155 (class, nested EntryHeader, Chunk and Loose with their members, the size, 0x1c60)
    class Index
    {
    public:
        // src: PDB 1.10.155 (struct, the size, 0x10)
        struct EntryHeader
        {
            BSResource::ID NameID;
            unsigned char DataFileIndex;
            unsigned char ChunkCount;
            unsigned short ChunkOffsetOrType;
        };

        // src: PDB 1.10.155 (struct, members, the size, 0x10)
        struct Chunk
        {
            unsigned __int64 DataFileOffset;
            unsigned int CompressedSize;
            unsigned int UncompressedSize;
        };

        // src: PDB 1.10.155 (struct, members, the size, 0x10)
        struct Loose
        {
            BSResource::Location* pLocation;
            BSFixedString NameText;
        };

        // src: PDB 1.10.155 (class, base EntryHeader, members, QIsChunk, QIsLoose, QChunk, QLoose, the size, 0x28)
        class Entry : public EntryHeader
        {
        public:
            bool QIsChunk() const { return ChunkOffsetOrType != 0; }
            bool QIsLoose() const { return ChunkOffsetOrType == 0; }
            Chunk* QChunk() { return reinterpret_cast<Chunk*>(Buffer); }
            const Chunk* QChunk() const { return reinterpret_cast<const Chunk*>(Buffer); }
            Loose* QLoose() { return reinterpret_cast<Loose*>(Buffer); }
            const Loose* QLoose() const { return reinterpret_cast<const Loose*>(Buffer); }

            char Buffer[16];
            BSFixedString StringName;
        };

        // src: PDB 1.10.155 (class, base, member, the size, 0x170)
        class CursorWithEntry
        {
        public:
            CursorWithEntry(const BSResource::Archive2::Index::CursorWithEntry& arRhs);
            CursorWithEntry();
            ~CursorWithEntry();

            unsigned char unknown000[0x148];
            Entry E;
        };

        // src: PDB 1.10.155 (GetDataFileAt)
        bool GetDataFileAt(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspStream, unsigned int aIndex)
        {
            bool bInRange = aIndex < DataFileCount;
            if (bInRange)
            {
                arspStream = DataFileA[aIndex];
            }
            return bInRange;
        }

        unsigned char unknown000[0x30];
        BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> DataFileA[256];
        unsigned char unknown830[0x800];
        unsigned char unknown1030[0xC00];
        unsigned int DataFileCount;
        unsigned char unknown1c34[0x2C];
    };
}}

namespace BSResource { namespace SDirectory2
{
    // src: PDB 1.10.155 (class, base CursorWithEntry, member, the size, 0x178)
    class Cursor : public Archive2::Index::CursorWithEntry
    {
    public:
        Archive2::Index* pIndex;
    };
}}

namespace BSResource { namespace SDirectory2
{
// src: PC_PDB_2019 0x141b71b00
bool Retrieve(BSResource::SDirectory2::Cursor& arCursor, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspStream)
{
    AutoMemContext memContext(MC_FILE_SYSTEM, false, __FILE__, __LINE__);

    bool bResult = false; // the function's result flag, carried through the branches to the return (the PDB lists no such local)

    if (arCursor.E.QIsLoose())
    {
        bResult = arCursor.E.QLoose()->pLocation->CreateStream(arCursor.E.QLoose()->NameText.QString(), arspStream, false, 0) == BSResource::EC_NONE;
    }
    else if (arCursor.E.DataFileIndex < arCursor.pIndex->DataFileCount)
    {
        BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spDataFile; // the data-file stream handle fetched from the index, owned for the rest of the function (the PDB lists no such local)
        arCursor.pIndex->GetDataFileAt(spDataFile, arCursor.E.DataFileIndex);

        arspStream = new BSResource::Archive2::ReaderStream(spDataFile, arCursor.E.QChunk()->DataFileOffset, arCursor.E.QChunk()->CompressedSize, arCursor.E.QChunk()->UncompressedSize, arCursor.E.StringName, false, (arCursor.E.ChunkOffsetOrType >> 15) & 1, arCursor.E.DataFileIndex);
        bResult = true;
    }

    return bResult;
}
}}
}   // namespace f4m_141b71b00
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
