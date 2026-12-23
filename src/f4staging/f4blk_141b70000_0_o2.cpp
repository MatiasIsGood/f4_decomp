// src/f4staging/f4blk_141b70000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141b702e0
namespace f4m_141b702e0 {
// Constructs a record by taking over `data` (an owned pointer and a three-field buffer; the source is left empty),
// initialising the part at +0x20 from `owner` (FUN_141b6f0e0), and storing `owner` and the two values. Real names
// unknown.

struct OwnedPointer141b702e0
{
    OwnedPointer141b702e0(OwnedPointer141b702e0&& other) : pointer(other.pointer) { other.pointer = 0; }

    void* pointer;
};

struct Buffer141b702e0
{
    Buffer141b702e0(Buffer141b702e0&& other) : data(other.data), end(other.end), count(other.count)
    {
        other.data = 0;
        other.end = 0;
        other.count = 0;
    }

    void* data;       // 00
    void* end;        // 08
    uint32_t count;   // 10
};

struct Data141b702e0
{
    Data141b702e0(Data141b702e0&& other) : owned(static_cast<OwnedPointer141b702e0&&>(other.owned)),
                                           buffer(static_cast<Buffer141b702e0&&>(other.buffer))
    {
    }

    OwnedPointer141b702e0 owned;   // 00
    Buffer141b702e0 buffer;        // 08
};

struct Owner141b702e0;

struct Link141b702e0
{
    void FUN_141b6f0e0(Owner141b702e0* owner);

    void* unk00;   // 00
    void* unk08;   // 08
};

struct Record141b702e0
{
    Record141b702e0(Data141b702e0&& source, Owner141b702e0* owner, int32_t first, int32_t second);

    Data141b702e0 data;        // 00
    Link141b702e0 link;        // 20
    Owner141b702e0* owner;     // 30
    int32_t first;             // 38
    int32_t second;            // 3c
};

Record141b702e0::Record141b702e0(Data141b702e0&& source, Owner141b702e0* owner, int32_t first, int32_t second)
    : data(static_cast<Data141b702e0&&>(source))
{
    link.FUN_141b6f0e0(owner);
    this->owner = owner;
    this->first = first;
    this->second = second;
}
}   // namespace f4m_141b702e0

// @f4 0x141b70360
namespace f4m_141b70360 {
extern unsigned char DAT_145c06000[];
extern void* DAT_145c05fe8;
void* FUN_141b74900(void*);

void FUN_141b70360()
{
    if (DAT_145c05fe8 == 0)
    {
        DAT_145c05fe8 = FUN_141b74900(DAT_145c06000);
    }
}
}   // namespace f4m_141b70360

// @f4 0x141b70390
namespace f4m_141b70390 {
// src: RTTI - the callee references MemoryCacheLocation@Manager@Archive2@BSResource, and the
// neighbouring singletons in this module use the "Kill..." naming (BSResource::SDirectory2).
extern "C" {
    extern void* DAT_145c05fe8;
    void FUN_141b756f0(void* manager);
}

// Destroys the Archive2 resource manager singleton, if it is live, and clears its slot.
void KillArchive2ResourceManager()
{
    void* manager = DAT_145c05fe8;
    if (manager)
    {
        FUN_141b756f0(manager);
        DAT_145c05fe8 = nullptr;
    }
}
}   // namespace f4m_141b70390

// @f4 0x141b70490
namespace f4m_141b70490 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void* DAT_142e135b8;
extern "C" void* DAT_142e134d8;

struct Cls_141b70490 {
    void* vtable;
    uint8_t unk08[8];
    void* unk10;
    uint8_t unk18[0x10];
    void* unk28;
};

struct RefCounted_141b70490 {
    void* vtable;
    uint8_t unk08[4];
    volatile long refCount;
};

extern "C" void FUN_141b70490(Cls_141b70490* self)
{
    self->vtable = &DAT_142e135b8;
    FUN_141b41e60(&self->unk28);
    RefCounted_141b70490* rc = static_cast<RefCounted_141b70490*>(self->unk10);
    if (rc != nullptr) {
        long eax = rc->refCount;
        long edx;
        long r8d;
        do {
            edx = eax;
            r8d = eax - 0x1000;
            eax = _InterlockedCompareExchange(&rc->refCount, r8d, eax);
        } while (eax != edx);
        if ((r8d & 0xfffff000) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
        }
    }
    self->vtable = &DAT_142e134d8;
}
}   // namespace f4m_141b70490

// @f4 0x141b70500
namespace f4m_141b70500 {
extern const void* DAT_142e134d8[];
extern const void* DAT_142e135b8[];

struct ArchiveRecord
{
    const void* dispatch;
    uint32_t recordIndex;
    long referenceFlags;

    void AddReference()
    {
        long observed = referenceFlags;
        long expected;
        do
        {
            expected = observed;
            observed = _InterlockedCompareExchange(&referenceFlags, expected + 0x1000, expected);
        } while (observed != expected);
    }
};

struct SharedName;
struct StreamBase
{
    const void* dispatch;
    uint32_t length;
    uint32_t flags;

    void CopyFrom(const StreamBase& source)
    {
        dispatch = DAT_142e134d8;
        length = source.length;
        flags = source.flags & 1;
    }
};

struct ReaderStream : StreamBase
{
    ArchiveRecord* record;
    void* readBuffer;
    uint64_t fileOffset;
    SharedName* name;
    uint32_t position;
    uint32_t packedSize;
    uint32_t unpackedSize;
    uint32_t formatFlags;
};

void FUN_141b41d70(SharedName** name, SharedName* const* source);

ReaderStream* FUN_141b70500(ReaderStream* stream, const ReaderStream& source)
{
    stream->CopyFrom(source);
    stream->dispatch = DAT_142e135b8;
    stream->record = source.record;
    ArchiveRecord* record = source.record;
    if (record)
        record->AddReference();
    stream->readBuffer = 0;
    stream->fileOffset = source.fileOffset;
    FUN_141b41d70(&stream->name, &source.name);
    stream->position = 0;
    stream->packedSize = source.packedSize;
    stream->unpackedSize = source.unpackedSize;
    stream->formatFlags = source.formatFlags & 0x23ff;
    return stream;
}
}   // namespace f4m_141b70500

// @f4 0x141b705c0
namespace f4m_141b705c0 {
// BSResource::Archive2::ReaderStream::DoClone  // src: PDB 1.10.155

extern "C" unsigned char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

void* FUN_141b0efd0(void* cbuffer, uint32_t size, uint32_t alignment, bool alignmentRequired);
void FUN_141b0f450(void* cbuffer, void* initFence);
void* FUN_141b70500(void* dst, void* src);
void FUN_1401b66d0(void* result, void* stream);

void FUN_141b705c0(void* self, void* result)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    void* clone = FUN_141b0efd0(DAT_1438cc980, 0x40, 0, false);
    if (clone != nullptr)
        clone = FUN_141b70500(clone, self);
    FUN_1401b66d0(result, clone);
}
}   // namespace f4m_141b705c0

// @f4 0x141b70630
namespace f4m_141b70630 {
// src: PC_PDB_2019 0x141b70630

namespace BSResource {
enum ErrorCode {
    kNone = 0,
    kUnsupported = 8
};

class Stream {
public:
    virtual ~Stream();
    virtual ErrorCode DoClone(Stream** apOut);
    virtual ErrorCode DoStat(void* apInfo);
    virtual ErrorCode DoGetName(void* apName);
    virtual ErrorCode DoSeek(uint64_t aOffset);
    virtual ErrorCode DoTell(uint64_t* apOffset);
    virtual ErrorCode DoFlush();
    virtual ErrorCode DoRead(void* apBuffer, uint64_t aSize, uint64_t aOffset, uint64_t* apRead);

    uint32_t uiSize;
    uint32_t uiFlags;
};

namespace Archive2 {
class ReaderStream : public Stream {
public:
    virtual ErrorCode DoOpen();

    Stream* spSource;
    void* pContext;
    uint64_t StartOffset;
    void* Name;
    uint32_t CurrentRelativeOffset;
    uint32_t CompressedSize;
    uint32_t UncompressedSize;
    uint32_t Flags;

private:
    __forceinline ErrorCode ReadSource(void* apBuffer, uint64_t aSize, uint64_t aOffset, uint64_t* apRead)
    {
        ErrorCode eResult = kUnsupported;
        if (!(spSource->uiFlags & 1))
            eResult = spSource->DoRead(apBuffer, aSize, aOffset, apRead);
        return eResult;
    }
    __forceinline ErrorCode ReadU32(Stream* apSource, uint32_t* apOut, uint64_t aOffset, uint64_t* apRead)
    {
        ErrorCode eResult = kUnsupported;
        if (!(apSource->uiFlags & 1))
            eResult = apSource->DoRead(apOut, 4, aOffset, apRead);
        return eResult;
    }
    ErrorCode CreateStandardContext();
    ErrorCode CreatePlatformContext();
};
}
}

BSResource::ErrorCode BSResource::Archive2::ReaderStream::DoOpen()
{
    ErrorCode eErr = kNone;
    CurrentRelativeOffset = 0;
    if (Flags & 0x2000) {
        char cLength = 0;
        uint64_t uiRead = 0;
        Stream* pSource = spSource;
        if (pSource->uiFlags & 1)
            eErr = kUnsupported;
        else
            eErr = pSource->DoRead(&cLength, 1, StartOffset, &uiRead);
        CurrentRelativeOffset += cLength + 1;
        if (eErr)
            return eErr;
    }
    ErrorCode eRead = kUnsupported;
    uint32_t uiFlags2 = Flags;
    if (uiFlags2 & 0x100) {
        if (UncompressedSize == 0) {
            Stream* pSource = spSource;
            uint64_t uiOffset = CurrentRelativeOffset;
            uiOffset += StartOffset;
            uint64_t uiRead = 0;
            eRead = ReadU32(pSource, &UncompressedSize, uiOffset, &uiRead);
            CurrentRelativeOffset += 4;
            CompressedSize -= CurrentRelativeOffset;
            uiSize = UncompressedSize;
            if (eRead)
                return eRead;
        }
        return CreateStandardContext();
    } else if (uiFlags2 & 0x200) {
        if (UncompressedSize == 0) {
            Stream* pSource = spSource;
            uint64_t uiOffset = CurrentRelativeOffset;
            uiOffset += StartOffset;
            uint64_t uiRead = 0;
            eRead = ReadU32(pSource, &UncompressedSize, uiOffset, &uiRead);
            CurrentRelativeOffset += 4;
            CompressedSize -= CurrentRelativeOffset;
            uiSize = UncompressedSize;
            if (eRead)
                return eRead;
        }
        eErr = CreatePlatformContext();
        if (eErr != kNone) {
            Flags &= ~0x200u;
            Flags |= 0x100;
            return CreateStandardContext();
        }
    }
    return eErr;
}
}   // namespace f4m_141b70630

// @f4 0x141b707a0
namespace f4m_141b707a0 {
namespace BSResource {

// A stream that can be read at a given offset.
class AsyncStream {
public:
    virtual void Unknown0();
    virtual void Unknown1();
    virtual void Unknown2();
    virtual void Unknown3();
    virtual void Unknown4();
    virtual void Unknown5();
    virtual void Unknown6();
    virtual uint32_t ReadAt(void* buffer, uint64_t bytes, uint64_t offset, uint64_t& read);

    uint32_t unk08;
    uint8_t flags;
};

namespace Archive2 {

// Reads one file out of an archive.  src: RTTI (the class owning this virtual function)
class ReaderStream {
public:
    uint32_t FUN_141b707a0(void* buffer, uint64_t bytes, uint64_t& read);
    uint32_t FUN_141b70ed0(void* buffer, uint64_t bytes, uint64_t& read);
    uint32_t FUN_141b8ce80(void* buffer, uint64_t bytes, uint64_t& read);

    uint64_t unk00;
    uint64_t unk08;
    AsyncStream* source;
    uint64_t unk18;
    uint64_t startOffset;
    uint64_t unk28;
    uint32_t position;
    uint32_t unk34;
    uint32_t size;
    uint32_t flags;
};

// Reads from the file. Files stored in the two special forms (flag bits 8 and 9) go through their own readers;
// plain files are read straight from the archive at the file's offset. At the end of the file nothing is read and
// the result is 0; an unusable source gives 8.
uint32_t ReaderStream::FUN_141b707a0(void* buffer, uint64_t bytes, uint64_t& read)
{
    if (flags & 0x100) {
        return FUN_141b70ed0(buffer, bytes, read);
    }
    if (flags & 0x200) {
        return FUN_141b8ce80(buffer, bytes, read);
    }
    if (position < size) {
        AsyncStream* stream = source;
        uint64_t offset = position + startOffset;
        uint32_t result;
        if (stream->flags & 1) {
            result = 8;
        } else {
            result = stream->ReadAt(buffer, bytes, offset, read);
        }
        position += static_cast<uint32_t>(read);
        return result;
    }
    read = 0;
    return 0;
}

}
}
}   // namespace f4m_141b707a0

// @f4 0x141b708e0
namespace f4m_141b708e0 {
// src: REASONED clears the output field and returns the constant result.
uint32_t ClearQwordOutputAt0AndReturn8(const void*, const void*, const void*, uint64_t* output) {
    output[0] = 0;
    return 0x8;
}
}   // namespace f4m_141b708e0

// @f4 0x141b70900
namespace f4m_141b70900 {
// The result of a stream operation.  src: modding community (CommonLibF4 BSResource::ErrorCode)
enum ErrorCode {
    kNone = 0,
    kUnsupported = 8
};

// A resource stream: flags at 0xc (bit 0: unusable), slot 11 prefetches a range.  src: modding community (CommonLibF4 BSResource::StreamBase)
class Stream {
public:
    virtual ~Stream();
    virtual ErrorCode DoOpen();
    virtual void DoClose();
    virtual uint64_t DoGetKey() const;
    virtual ErrorCode DoGetInfo(void* info);
    virtual void DoClone(void* result) const;
    virtual ErrorCode DoRead(void* buffer, uint64_t bytes, uint64_t& read) const;
    virtual ErrorCode DoReadAt(void* buffer, uint64_t bytes, uint64_t offset, uint64_t& read) const;
    virtual ErrorCode DoWrite(const void* buffer, uint64_t bytes, uint64_t& written) const;
    virtual ErrorCode DoSeek(int64_t offset, uint32_t whence, uint64_t& position) const;
    virtual ErrorCode DoSetEndOfStream();
    virtual ErrorCode DoPrefetchAt(uint64_t bytes, uint64_t offset, uint32_t priority) const;

    uint32_t totalSize;
    uint32_t flags;
};

// A stream over a file inside an archive: its stream at 0x10, start offset at 0x20, sizes at 0x34/0x38, flags at 0x3c (0x300: compressed).  src: modding community (CommonLibF4 BSResource::Archive2::ReaderStream)
class ReaderStream : public Stream {
public:
    ErrorCode DoPrefetchAll(uint32_t priority) const;

    Stream* source;
    uint64_t unk18;
    uint64_t startOffset;
    uint64_t name;
    uint32_t currentRelativeOffset;
    uint32_t compressedSize;
    uint32_t uncompressedSize;
    uint32_t fileFlags;
};

// Prefetches the whole file from the archive: its stored (compressed or plain) bytes.  src: modding community (CommonLibF4 + Address Library)
ErrorCode ReaderStream::DoPrefetchAll(uint32_t priority) const
{
    uint32_t bytes = (fileFlags & 0x300) ? compressedSize : uncompressedSize;
    Stream* stream = source;
    if (stream->flags & 1) {
        return kUnsupported;
    }
    return stream->DoPrefetchAt(bytes, startOffset, priority);
}
}   // namespace f4m_141b70900

// @f4 0x141b70940
namespace f4m_141b70940 {
class ReaderStream;

void FUN_141b710a0(ReaderStream* stream);
void FUN_141b8cec0(ReaderStream* stream);

// A stream over a file inside an archive: its flags at 0x3c (0x100: zlib-compressed, 0x200: the other compression).  src: modding community (CommonLibF4 BSResource::Archive2::ReaderStream)
class ReaderStream {
public:
    void DoClose();

    char unk00[0x3c];
    uint32_t flags;
};

// Closes the archived file: frees the decompressor it used and clears the compression bits.  src: modding community (CommonLibF4 + Address Library)
void ReaderStream::DoClose()
{
    if (flags & 0x100) {
        FUN_141b710a0(this);
    } else if (flags & 0x200) {
        FUN_141b8cec0(this);
    }
    flags &= ~0x300;
}
}   // namespace f4m_141b70940

// @f4 0x141b70990
namespace f4m_141b70990 {
uint64_t FUN_141b41ed0(uint64_t, uint64_t);
uint64_t FUN_141b42170(uint64_t);

bool FUN_141b70990(uint64_t arg1, uint64_t arg2)
{
    FUN_141b41ed0(arg2, arg1 + 0x28);
    const uint64_t callResult2 = FUN_141b42170(arg1 + 0x28);
    return static_cast<uint32_t>(callResult2) != 0;
}
}   // namespace f4m_141b70990

// @f4 0x141b70c80
namespace f4m_141b70c80 {
// A resource stream: slot 3 gives its key.  src: modding community (CommonLibF4 BSResource::StreamBase)
class Stream {
public:
    virtual ~Stream();
    virtual uint32_t DoOpen();
    virtual void DoClose();
    virtual uint64_t DoGetKey() const;

    uint32_t totalSize;
    uint32_t flags;
};

// A stream over a file inside an archive: the archive's stream at 0x10, the file's start offset at 0x20.  src: modding community (CommonLibF4 BSResource::Archive2::ReaderStream)
class ReaderStream : public Stream {
public:
    uint64_t DoGetKey() const;

    Stream* source;
    uint64_t unk18;
    uint64_t startOffset;
};

// The key of a file in an archive: the archive's key combined with the file's offset.  src: modding community (CommonLibF4 + Address Library)
uint64_t ReaderStream::DoGetKey() const
{
    return source->DoGetKey() | startOffset;
}
}   // namespace f4m_141b70c80

// @f4 0x141b70cb0
namespace f4m_141b70cb0 {
namespace BSResource {
    namespace Archive2 {
        class ReaderStream;
    }
}

// src: RTTI (slot 19 of BSResource::Archive2::ReaderStream's vtable); the function's name is not known. It returns true.
bool FUN_141b70cb0(BSResource::Archive2::ReaderStream* object)
{
    return true;
}
}   // namespace f4m_141b70cb0

// @f4 0x141b70ed0
namespace f4m_141b70ed0 {
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount> class BSTSmartPointer
{
public:
    T* ptr;
};

namespace BSResource {

enum ErrorCode { kNone = 0, kUnknown = 1, kFailed = 3 };

class Stream
{
public:
    virtual ~Stream();
    unsigned int uiRefCount;
};

namespace Archive2 {

class ReaderStream : public Stream
{
public:
    class StandardContext
    {
    public:
        ErrorCode UpdateInput(const BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arSource, unsigned __int64 aStartOffset, unsigned int& arOffset, unsigned int aFlags) throw();

        uint8_t* pNextIn;
        unsigned int uiAvailIn;
        unsigned int uiTotalIn;
        uint8_t* pNextOut;
        unsigned int uiAvailOut;
        unsigned int uiTotalOut;
        uint8_t unk020[0x68 - 0x20];
        uint8_t* pBuffer;
        uint8_t* pReadPos;
        uint8_t unk078[0x94 - 0x78];
        unsigned int uiBufferSize;
        unsigned int uiBuffered;
    };

    ErrorCode StandardRead(void* apBuffer, unsigned __int64 aBytes, unsigned __int64& arRead) const throw();

    BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> spSource;
    StandardContext* pStandardCtx;
    const unsigned __int64 StartOffset;
    void* Name;
    unsigned int CurrentRelativeOffset;
    unsigned int CompressedSize;
    unsigned int UncompressedSize;
    unsigned int Flags;
};

}
}

extern "C" int inflate(BSResource::Archive2::ReaderStream::StandardContext* apStream, int aiFlush) throw();
extern "C" int inflateEnd(BSResource::Archive2::ReaderStream::StandardContext* apStream) throw();

// src: PC_PDB_2019 0x141b70ed0
BSResource::ErrorCode BSResource::Archive2::ReaderStream::StandardRead(void* apBuffer, unsigned __int64 aBytes, unsigned __int64& arRead) const throw()
{
    unsigned __int64 uiTotal = 0;
    ErrorCode eResult = kNone;
    unsigned char* pDest = static_cast<unsigned char*>(apBuffer);

    if (aBytes) {
    do {
        StandardContext* pCtx = pStandardCtx;
        if (pCtx->uiBuffered == 0) {
            eResult = pCtx->UpdateInput(spSource, StartOffset, const_cast<unsigned int&>(CurrentRelativeOffset), Flags & 0x1000);
            pCtx = pStandardCtx;
            if (pCtx->uiAvailIn != 0) {
                const unsigned int uiPrevOut = pCtx->uiTotalOut;
                pCtx->uiAvailOut = pCtx->uiBufferSize;
                pStandardCtx->pNextOut = pStandardCtx->pBuffer;
                pStandardCtx->pReadPos = pStandardCtx->pBuffer;
                const int iResult = inflate(pStandardCtx, 2);
                if (iResult == 0) {
                    pStandardCtx->uiBuffered = pStandardCtx->uiTotalOut - uiPrevOut;
                } else if (iResult == 1) {
                    pStandardCtx->uiBuffered = pStandardCtx->uiTotalOut - uiPrevOut;
                    inflateEnd(pStandardCtx);
                } else {
                    eResult = kFailed;
                }
            }
        }
        pCtx = pStandardCtx;
        const unsigned int uiBuffered = pCtx->uiBuffered;
        if (!uiBuffered)
            break;
        unsigned __int64 uiCount = uiBuffered;
        if (aBytes < uiCount)
            uiCount = aBytes;
        if (pDest) {
            memcpy_s(pDest, uiCount, pCtx->pReadPos, uiCount);
            pDest += uiCount;
        }
        pStandardCtx->pReadPos += uiCount;
        pStandardCtx->uiBuffered -= static_cast<unsigned int>(uiCount);
        uiTotal += static_cast<unsigned int>(uiCount);
        aBytes -= uiCount;
    } while (aBytes && eResult == kNone);
    arRead = uiTotal;
    } else {
    arRead = 0;
    }
    return eResult;
}
}   // namespace f4m_141b70ed0
