// src/f4staging/f4blk_141af0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include <string.h>

// @f4 0x141af5810
namespace f4m_141af5810 {
// src: PC_PDB_2019 0x141af5810 (the function name and its parameter)

// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types in this file)
// src: PDB 1.10.155 (constructors, destructor, copy assignment, member uiRefCount, the size, 0x4)
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted(const BSIntrusiveRefCounted&);
    BSIntrusiveRefCounted();
    ~BSIntrusiveRefCounted();
    BSIntrusiveRefCounted& operator=(const BSIntrusiveRefCounted&);

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (the intrusive ref-count policy struct)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PDB 1.10.155 (class template, member pPtr, the size, 0x8)
template <class T0, class AllocT>
class BSTSmartPointer
{
public:
    T0* pPtr;
};

class BSXAudio2DataSrc;


// src: PDB 1.10.155 (class template, bases, methods and their parameters; the size)
class BSTSmallArrayHeapAllocatorCore
{
public:
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;

    unsigned int QAllocSize() const { return uiAllocSize; }
    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    const void* QBuffer() const { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
};

template <int I0>
class BSTSmallArrayHeapAllocator;

// src: PDB 1.10.155 (class template specialization, the extended-buffer union, QAllocSize and QBuffer, the size, 0x28)
template <>
class BSTSmallArrayHeapAllocator<32>
{
public:
    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        unsigned char BufferSpaceExtension[40];
    } ExtendedBuffer;

    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }
};

// src: PDB 1.10.155 (class template, bases, QAllocSize, AddUninitialized, operator[] and Add with their parameters)
template <class T0, class AllocT>
class BSTArray : public AllocT, public BSTArrayBase
{
public:
    unsigned int QAllocSize() const { return AllocT::QAllocSize(); }
    unsigned int AddUninitialized()
    {
        BSTArrayAllocatorFunctor<AllocT> functor(this);
        return BSTArrayBase::AddUninitialized(functor, QAllocSize(), sizeof(T0));
    }
    T0& operator[](unsigned int uiIndex) { return static_cast<T0*>(AllocT::QBuffer())[uiIndex]; }
    unsigned int Add(const T0& aItem)
    {
        unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff)
            new (&(*this)[uiIndex]) T0(aItem);
        return uiIndex;
    }
};

// src: PDB 1.10.155 (the memory contexts this function sets, with their literal values)
enum MEM_CONTEXT
{
    MC_AUDIO_VOICE = 0x30,
    MC_AUDIO_MUSIC = 0x31
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = memContext;
    }
    void Leave() { DAT_146a8c9c0 = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};


namespace BSResource
{
    // src: PDB 1.10.155 (base class, members uiFile, uiExt and uiDir, the size, 0xc)
    struct ID
    {
        unsigned int uiFile;
        unsigned int uiExt;
        unsigned int uiDir;
    };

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

    class StreamBase;
    class AsyncStream;
}

namespace BSExternalAudioIO
{
    // src: PDB 1.10.155 (base class, members at their offsets, the size, 0x18)
    struct ExternalLoad : public BSIntrusiveRefCounted
    {
        unsigned int uiBufferSize;
        unsigned int uiSourceSize;
        unsigned int uiStreamOffset;
        void* pBuffer;
    };
}

// src: PDB 1.10.155 (base class, virtual slots 0 to 3, the flag and size helpers, member uiFlags, the size, 0x10)
class BSAudioDataSrcBase : public BSIntrusiveRefCounted
{
public:
    BSAudioDataSrcBase();

    virtual ~BSAudioDataSrcBase();
    virtual unsigned int GetStorageSize() const = 0;
    virtual unsigned int GetDurationMS() const = 0;
    virtual unsigned int GetDecayMS() const = 0;

    void SetAsSample();
    void SetAsStream();
    void SetHasInteriorLoopData();
    bool QIsSample() const;
    bool QIsStream() const;
    bool QIsReady() const;
    bool QContainsInteriorLoopData() const;

    unsigned int uiFlags;
};

template <class T0, int I1>
class BSTSmallArray;

// src: PDB 1.10.155 (class template, base class, the static platform extensions, members spAsyncStream and pExtPayload, the size, 0x20)
template <class T0>
class BSAudioDataSrc : public BSAudioDataSrcBase
{
public:
    BSAudioDataSrc();

    virtual ~BSAudioDataSrc();

    static BSTSmallArray<BSResource::ID, 3> PlatformExtensionsA;

    BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> spAsyncStream;
    BSExternalAudioIO::ExternalLoad* pExtPayload;
};

// src: PDB 1.10.155 (members at their offsets, the size, 0x12)
struct tWAVEFORMATEX
{
    unsigned short wFormatTag;
    unsigned short nChannels;
    unsigned long nSamplesPerSec;
    unsigned long nAvgBytesPerSec;
    unsigned short nBlockAlign;
    unsigned short wBitsPerSample;
    unsigned short cbSize;
};

// src: PDB 1.10.155 (members at their offsets, the size, 0x10)
struct _GUID
{
    unsigned long Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char Data4[8];
};

// src: PDB 1.10.155 (members at their offsets, the samples union, the size, 0x28)
struct WAVEFORMATEXTENSIBLE
{
    tWAVEFORMATEX Format;
    union
    {
        unsigned short wValidBitsPerSample;
        unsigned short wSamplesPerBlock;
        unsigned short wReserved;
    } Samples;
    unsigned long dwChannelMask;
    _GUID SubFormat;
};

// src: PDB 1.10.155 (members at their offsets, the size, 0x34)
struct XMA2WAVEFORMATEX
{
    tWAVEFORMATEX wfx;
    unsigned short NumStreams;
    unsigned long ChannelMask;
    unsigned long SamplesEncoded;
    unsigned long BytesPerBlock;
    unsigned long PlayBegin;
    unsigned long PlayLength;
    unsigned long LoopBegin;
    unsigned long LoopLength;
    unsigned char LoopCount;
    unsigned char EncoderVersion;
    unsigned short BlockCount;
};

namespace RiffFile
{
    // src: PDB 1.10.155 (union of the two format types, the size, 0x34)
    union XAudio2CompatibleFormat
    {
        WAVEFORMATEXTENSIBLE WavFmt;
        XMA2WAVEFORMATEX XMA2Fmt;
    };

    // src: PDB 1.10.155 (members at their offsets, the flag helpers, the size, 0x40)
    struct RiffMetaData
    {
        RiffMetaData(const RiffMetaData&);
        RiffMetaData(XAudio2CompatibleFormat& arFormatData);
        RiffMetaData& operator=(const RiffMetaData&);

        bool QValid() const;
        void SetValid(bool abValid);
        void SetBaseRiffRead();
        bool QBaseRiffRead() const;
        void SetFormatRead();
        bool QFormatRead() const;
        void SetFoundPCMLoop();
        bool QFoundPCMLoop() const;
        bool QIsXMA2() const;
        bool QIsxWMA() const;
        void SetNeedsEndian(bool abNeedsEndian);
        bool QNeedsEndian() const;
        bool QAudioDataNeedsEndian() const;

        XAudio2CompatibleFormat& rFormatData;
        BSTArray<unsigned int, BSTArrayHeapAllocator> CuePointsA;
        unsigned int uiDataIndex;
        unsigned int uiDataSize;
        unsigned int uiDPDSIndex;
        unsigned int uiDPDSPackets;
        unsigned int uiPCMLoopBegin;
        unsigned int uiPCMLoopEnd;
        unsigned int uiFlags;
    };

}

// src: PDB 1.10.155 (base class, virtual slots 1 to 3, the nested buffer and packet types, members at their offsets, the size, 0xe0)
class BSXAudio2DataSrc : public BSAudioDataSrc<BSXAudio2DataSrc>
{
public:
    enum AsyncOpenState
    {
        AOS_NONE = 0,
        AOS_READING_HEAD = 1,
        AOS_READING_TAIL = 2,
        AOS_FINISHED = 3,
        AOS_COUNT = 4
    };

    struct XAud2SoundBuffer
    {
        XAud2SoundBuffer();

        unsigned int uiSize;
        unsigned char* pbBuffer;
    };

    struct StreamPacket : public BSIntrusiveRefCounted
    {
        unsigned int uiPlaybackBufferUtilization;
        unsigned int uiDataOffset;
        unsigned int uiFlags;
        unsigned int uiReleasesQueued;
        unsigned int uiSubmitOrdinal;
        unsigned int pDPDSPackets[70];
        unsigned char pPlaybackBuffer[65536];
        unsigned char unknown10130[0x28];
    };

    BSXAudio2DataSrc(const BSXAudio2DataSrc&);
    BSXAudio2DataSrc();
    BSXAudio2DataSrc& operator=(const BSXAudio2DataSrc&);

    virtual ~BSXAudio2DataSrc();
    virtual unsigned int GetStorageSize() const;
    virtual unsigned int GetDurationMS() const;
    virtual unsigned int GetDecayMS() const;

    static const unsigned int uiStreamBufferCountC;
    static const unsigned int uiStreamBufferSizeC;
    static const unsigned int uiStreamSizeC;

    static void ReleaseStreamPacket(StreamPacket* apPacket);

    RiffFile::XAudio2CompatibleFormat XA2Format;
    RiffFile::RiffMetaData RiffData;
    unsigned char unknown098[0x28];
    unsigned int* pDPDSArray;
    XAud2SoundBuffer LeadBuff;
    AsyncOpenState eAsyncState;
};

extern BSSpinLock DAT_145b0d6d0;  // (anonymous namespace)::PacketLock (src: PDB 1.10.155; no map name)
extern BSTArray<BSXAudio2DataSrc::StreamPacket*, BSTSmallArrayHeapAllocator<32> > DAT_143842d50;  // (anonymous namespace)::PacketPool, a BSTSmallArray<StreamPacket*, 4> in the PDB, read through its array base (src: PDB 1.10.155; no map name)

// src: PC_PDB_2019 0x141af5810
void BSXAudio2DataSrc::ReleaseStreamPacket(StreamPacket* apPacket)
{
    AutoMemContext memContext(MC_AUDIO_MUSIC, false, __FILE__, __LINE__);
    BSAutoLock<BSSpinLock> lock(&DAT_145b0d6d0);

    if (DAT_143842d50.size >= 8)
    {
        if (apPacket)
            MemoryManager::Instance().Deallocate(apPacket, false);
    }
    else
    {
        DAT_143842d50.Add(apPacket);
    }
}
}   // namespace f4m_141af5810

// @f4 0x141af5b10
namespace f4m_141af5b10 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace RiffFile {

struct XAudio2CompatibleFormat
{
    unsigned char formatData[0x38];
};

struct RiffMetaData
{
    RiffMetaData(XAudio2CompatibleFormat* apFormat)
        : pFormat(apFormat), uiDataOffset(0), uiDataSize(0), uiSeekOffset(0), uiSeekCount(0)
    {
    }

    XAudio2CompatibleFormat* pFormat;
    BSTArray<unsigned int> SeekTable;
    unsigned __int64 uiDataOffset;
    unsigned __int64 uiDataSize;
    unsigned __int64 uiSeekOffset;
    unsigned int uiSeekCount;
};

}

namespace BSResource {
namespace AsyncStream {

struct PacketAlignedBuffer
{
    PacketAlignedBuffer() : uiResultOffset(0), uiBufferSize(0), pAllocated(0), uiDataRequestSize(0), uiDataSize(0) {}

    unsigned __int64 uiResultOffset;
    unsigned int uiBufferSize;
    void* pAllocated;
    unsigned __int64 uiDataRequestSize;
    unsigned __int64 uiDataSize;
};

}
}

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}

    T* pObject;
};

class BSAudioStream;

template <class T>
class BSAudioDataSrc
{
public:
    BSAudioDataSrc() : uiStreamPos(0) {}
    virtual ~BSAudioDataSrc();

    BSTSmartPointer<BSAudioStream> spStream;
    BSTSmartPointer<BSAudioStream> spAsyncStream;
    unsigned __int64 uiStreamPos;
};

class BSXAudio2DataSrc : public BSAudioDataSrc<BSXAudio2DataSrc>
{
public:
    struct XAud2SoundBuffer
    {
        XAud2SoundBuffer() : uiSize(0), pData(0) {}

        unsigned int uiSize;
        void* pData;
    };

    enum AsyncOpenState
    {
        ASYNC_OPEN_NONE
    };

    BSXAudio2DataSrc();
    virtual ~BSXAudio2DataSrc();

    RiffFile::XAudio2CompatibleFormat XA2Format;
    RiffFile::RiffMetaData RiffData;
    BSResource::AsyncStream::PacketAlignedBuffer AsyncBuffer;
    unsigned int* pDPDSArray;
    XAud2SoundBuffer LeadBuff;
    AsyncOpenState eAsyncState;
};

// src: PC_PDB_2019 0x141af5b10
BSXAudio2DataSrc::BSXAudio2DataSrc() : RiffData(&XA2Format), pDPDSArray(0), eAsyncState(ASYNC_OPEN_NONE)
{
}
}   // namespace f4m_141af5b10

// @f4 0x141af5bd0
namespace f4m_141af5bd0 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void FUN_141b0f450(char*, unsigned int*);
extern void FUN_141b0f2e0(MemoryManager*, void*, bool);
extern void FUN_141b10fc0(BSTArrayBase*);
extern void FUN_141b11250(BSTArrayHeapAllocator*);

extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned value) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

static __forceinline void MemFree(void* apMem) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(reinterpret_cast<MemoryManager*>(DAT_1438cc980), apMem, false);
}

namespace BSResource {
class Stream {
public:
    virtual ~Stream();
    virtual int DoOpen();
    virtual void DoClose();
    unsigned totalSize;
    long flags;

    void Close() {
        long expected;
        do {
            expected = flags;
        } while (_InterlockedCompareExchange(&flags, expected & ~0xe, expected) != expected);
        DoClose();
    }
    void DecRef() {
        long observed = flags;
        long previous;
        long updated;
        do {
            previous = observed;
            updated = previous - 0x1000;
            observed = _InterlockedCompareExchange(&flags, updated, previous);
        } while (observed != previous);
        if ((updated & 0xfffff000u) == 0)
            delete this;
    }
};
}

template <class T>
class BSTSmartPointer {
public:
    T* pPtr;
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    void Reset() {
        T* outgoing = pPtr;
        if (outgoing) {
            pPtr = 0;
            outgoing->DecRef();
        }
    }
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

class BSAudioDataSrcBase {
public:
    virtual ~BSAudioDataSrcBase() {}
    unsigned uiRefCount;
};

template <class T>
class BSAudioDataSrc : public BSAudioDataSrcBase {
public:
    virtual ~BSAudioDataSrc() {
        if (spStream)
            spStream->DecRef();
    }
    BSTSmartPointer<BSResource::Stream> spStream;
    volatile long* pSharedCount;
};

struct RiffMetaData {
    void* pHeader;
    BSTArray<unsigned int> Chunks;
    char rest[0x40 - 0x20];
};

struct PacketAlignedBuffer {
    char head[0x10];
    void* pBuffer;
    char rest[0x28 - 0x18];
};

class BSXAudio2DataSrc : public BSAudioDataSrc<BSXAudio2DataSrc> {
public:
    struct XAud2SoundBuffer {
        unsigned uiSize;
        void* pData;
    };
    virtual ~BSXAudio2DataSrc();

    char XA2Format[0x38];
    RiffMetaData RiffData;
    PacketAlignedBuffer AsyncBuffer;
    unsigned int* pDPDSArray;
    XAud2SoundBuffer LeadBuff;
    int eAsyncState;
};

// src: PC_PDB_2019 0x141af5bd0
BSXAudio2DataSrc::~BSXAudio2DataSrc()
{
    MemoryContext context(48);
    if (spStream) {
        spStream->Close();
        spStream.Reset();
    }
    if (pSharedCount)
        _InterlockedDecrement(pSharedCount);
    else
        MemFree(AsyncBuffer.pBuffer ? AsyncBuffer.pBuffer : LeadBuff.pData);
    MemFree(pDPDSArray);
}
}   // namespace f4m_141af5bd0

// @f4 0x141af5f40
namespace f4m_141af5f40 {
// The memory context of the calling thread: allocations are tagged with it.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for the lifetime of the scope.
class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

class MemoryManager {
public:
    // A scratch allocation that lives as long as the object.
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(uint64_t auiSize, uint64_t auiAlignment);
        ~AutoScrapBuffer();

        void* GetPtr() const { return pData; }

        void* pData;
    };
};

namespace BSContainer {
    enum ForEachResult {
        Continue = 0,
        Stop = 1
    };
}

namespace BSResource {
    enum ErrorCode {
        RC_OK = 0
    };

    enum SeekMode {
        SEEK_BEGIN = 0
    };

    struct FileID {
        uint32_t uiFile;
        uint32_t uiExt;
    };

    struct ID : FileID {
        uint32_t uiDir;
    };

    class AsyncStream;

    // A stream: its state bits sit in the low bits of the flags word, the reference count in the top 20 bits.
    class StreamBase {
    public:
        virtual ~StreamBase();
        virtual ErrorCode DoOpen() = 0;
        virtual void DoClose() = 0;

        void SetFlags(uint32_t auiFlags)
        {
            long previous;
            do {
                previous = iFlags;
            } while (_InterlockedCompareExchange(&iFlags, previous | auiFlags, previous) != previous);
        }

        void ClearFlags(uint32_t auiFlags)
        {
            long previous;
            do {
                previous = iFlags;
            } while (_InterlockedCompareExchange(&iFlags, previous & ~auiFlags, previous) != previous);
        }

        bool IsWritable() const { return (iFlags & 1) != 0; }

        void DecRef()
        {
            long current = iFlags;
            long previous;
            long replacement;
            do {
                previous = current;
                replacement = previous - 0x1000;
                current = _InterlockedCompareExchange(&iFlags, replacement, previous);
            } while (current != previous);
            if ((replacement & 0xfffff000) == 0)
                delete this;
        }

        uint32_t uiTotalSize;   // 08
        long iFlags;            // 0c
    };

    template <class T>
    class BSTSmartPointer {
    public:
        BSTSmartPointer() : pObject(0) {}
        ~BSTSmartPointer()
        {
            if (pObject)
                pObject->DecRef();
        }

        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    class Stream : public StreamBase {
    public:
        virtual void Unk18();
        virtual void Unk20();
        virtual void Unk28();
        virtual ErrorCode DoRead(void* apBuffer, uint64_t auiBytes, uint64_t& arRead) const;
        virtual void Unk38();
        virtual void Unk40();
        virtual ErrorCode DoSeek(uint64_t auiOffset, SeekMode aeMode, uint64_t& arPos) const;
        virtual void Unk50();
        virtual void Unk58();
        virtual void Unk60();
        virtual void Unk68();
        virtual void Unk70();
        virtual void Unk78();
        virtual ErrorCode DoCreateAsync(BSTSmartPointer<AsyncStream>& arStream) const;

        __forceinline ErrorCode Open()
        {
            SetFlags(0xe);
            return DoOpen();
        }

        __forceinline void Close()
        {
            ClearFlags(0xe);
            DoClose();
        }
    };

    class AsyncStream : public StreamBase {
    public:
        __forceinline ErrorCode Open()
        {
            SetFlags(8);
            return DoOpen();
        }
    };
}

namespace RiffFile {
    struct XAudio2CompatibleFormat {
        uint16_t wFormatTag;        // 00
        uint16_t nChannels;         // 02
        uint32_t nSamplesPerSec;    // 04
        uint32_t nAvgBytesPerSec;   // 08
        uint16_t nBlockAlign;       // 0c
        uint16_t wBitsPerSample;    // 0e
        uint8_t pad10[0x28];
    };

    struct RiffMetaData {
        uint8_t pad00[0x20];
        uint32_t uiDataOffset;      // 20
        uint32_t uiDataSize;        // 24
        uint32_t uiDPDSOffset;      // 28
        uint32_t uiDPDSCount;       // 2c
        uint8_t pad30[8];
        uint8_t ucFlags;            // 38
        uint8_t pad39[7];
    };

    void ScanRiff(void* apData, uint32_t auiSize, uint32_t auiOffset, RiffMetaData& arData, uint32_t& arParsed);
    uint32_t QRiffChunkHeaderSize();
}

template <uint32_t N>
class BSTSmallArrayHeapAllocator {};

template <class T, class Allocator>
class BSTArray {
public:
    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const;
};

class BSAudioManager {
public:
    uint8_t pad00[0x1f0];
    uint32_t uiStreamingThreshold;   // 1f0
};

BSAudioManager* FUN_141ac9a70();

class BSXAudio2DataSrc;

template <class T>
class BSAudioDataSrc {
public:
    // Finds the stream of a queued file.
    class SyncStreamFinder {
    public:
        SyncStreamFinder(const BSResource::ID& arID, BSResource::BSTSmartPointer<BSResource::Stream>& arStream)
            : eResult(BSResource::ErrorCode(1)), pID(&arID), pStream(&arStream) {}

        BSResource::ErrorCode eResult;
        const BSResource::ID* pID;
        BSResource::BSTSmartPointer<BSResource::Stream>* pStream;
        uint32_t uiExt;
    };

    bool GetStreaming() const { return (iFlags >> 25) & 1; }

    uint8_t pad00[0xc];
    uint32_t iFlags;                                                    // 0c
    BSResource::BSTSmartPointer<BSResource::AsyncStream> spAsyncStream;  // 10
    uint8_t pad18[8];
};

extern BSTArray<BSResource::ID, BSTSmallArrayHeapAllocator<36> > DAT_143842d08;
extern uint32_t DAT_145b0d704;
extern uint32_t DAT_145b0d6e4;

class BSXAudio2DataSrc : public BSAudioDataSrc<BSXAudio2DataSrc> {
public:
    struct XAud2SoundBuffer {
        uint32_t uiSize;
        void* pData;
    };

    bool DoQueuedSyncOpen(const BSResource::ID& arFileID);

    RiffFile::XAudio2CompatibleFormat XA2Format;   // 20
    RiffFile::RiffMetaData RiffData;               // 58
    uint8_t AsyncBuffer[0x28];                     // 98
    uint32_t* pDPDSArray;                          // c0
    XAud2SoundBuffer LeadBuff;                     // c8
    uint32_t eAsyncState;                          // d8
};

// Opens a queued sound file synchronously: reads its head, parses the RIFF chunks (and the tail chunks after the
// data), and keeps the decode table and the lead buffer.
// src: PC_PDB_2019 0x141af5f40
bool BSXAudio2DataSrc::DoQueuedSyncOpen(const BSResource::ID& arFileID)
{
    MemoryContextScope context(0x30);
    bool bResult = true;
    BSResource::BSTSmartPointer<BSResource::Stream> spstream;
    SyncStreamFinder finder(arFileID, spstream);
    DAT_143842d08.ForEach(finder);
    if (finder.eResult == BSResource::RC_OK && *finder.pStream) {
        if (spstream->Open() == BSResource::RC_OK) {
            uint32_t uiSize = spstream->uiTotalSize;
            if (uiSize > FUN_141ac9a70()->uiStreamingThreshold) {
                if (finder.uiExt == DAT_145b0d704 || finder.uiExt == DAT_145b0d6e4) {
                    uint32_t uiMax = finder.uiExt == DAT_145b0d704 ? uiSize / 2500 + 0x30080 : 0x30000;
                    if (uiMax < uiSize)
                        uiSize = uiMax;
                }
            }
            if (uiSize < spstream->uiTotalSize) {
                if (spstream->DoCreateAsync(spAsyncStream) == BSResource::RC_OK && spAsyncStream->Open() == BSResource::RC_OK) {
                    iFlags &= ~0x1000000;
                    iFlags |= 0x2000000;
                }
            } else {
                iFlags &= ~0x2000000;
                iFlags |= 0x1000000;
            }

            MemoryManager::AutoScrapBuffer buffer(uiSize, 8);
            uint64_t uiread = 0;
            if (!spstream->IsWritable() && spstream->DoRead(buffer.GetPtr(), uiSize, uiread) == BSResource::RC_OK && uiread == uiSize) {
                char* pData = (char*)buffer.GetPtr();
                if (*(uint32_t*)pData == 0x455a5546 || *(uint32_t*)pData == 0x46555a45) {
                    uint32_t uiSkip = ((uint32_t*)pData)[2] + 12;
                    pData += uiSkip;
                    uiSize -= uiSkip;
                }
                uint32_t uibytesParsed = 0;
                RiffFile::ScanRiff(pData, uiSize, 0, RiffData, uibytesParsed);
                uint32_t uiTail = (RiffData.ucFlags & 1) ? spstream->uiTotalSize - uibytesParsed : 0;
                if (uiTail > RiffFile::QRiffChunkHeaderSize()) {
                    {
                        MemoryManager::AutoScrapBuffer tailBuffer(uiTail, 8);
                        uint64_t ulout = 0;
                        if (spstream->DoSeek(uibytesParsed, BSResource::SEEK_BEGIN, ulout) == BSResource::RC_OK && ulout == uibytesParsed
                            && !spstream->IsWritable() && spstream->DoRead(tailBuffer.GetPtr(), uiTail, ulout) == BSResource::RC_OK
                            && ulout == uiTail) {
                            uint32_t uitailBytesParsed = 0;
                            RiffFile::ScanRiff(tailBuffer.GetPtr(), uiTail, uibytesParsed, RiffData, uitailBytesParsed);
                        }
                    }
                    bResult = true;
                }
                spstream->Close();
                if (RiffData.ucFlags & 1) {
                    if (0x161 == XA2Format.wFormatTag) {
                        uint32_t uiCount = RiffData.uiDPDSCount;
                        if (!uiCount || !XA2Format.nBlockAlign || RiffData.uiDataSize / XA2Format.nBlockAlign != uiCount) {
                            bResult = false;
                            goto done;
                        }
                        bResult = true;
                        pDPDSArray = new uint32_t[uiCount];
                        memcpy_s(pDPDSArray, RiffData.uiDPDSCount * sizeof(uint32_t), pData + RiffData.uiDPDSOffset, RiffData.uiDPDSCount * sizeof(uint32_t));
                    }
                    uiSize -= RiffData.uiDataOffset;
                    if (RiffData.uiDataSize < uiSize)
                        uiSize = RiffData.uiDataSize;
                    if (GetStreaming())
                        uiSize -= uiSize % (XA2Format.nBlockAlign * 3);
                    LeadBuff.uiSize = uiSize;
                    LeadBuff.pData = new char[uiSize];
                    memcpy_s(LeadBuff.pData, uiSize, pData + RiffData.uiDataOffset, uiSize);
                }
            } else {
                spstream->Close();
            }
done:;
        }
    }
    return (RiffData.ucFlags & 1) && bResult;
}
}   // namespace f4m_141af5f40
