// src/f4staging/f4blk_141b90000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <intrin.h>

// @f4 0x141b94010
namespace f4m_141b94010 {
namespace BSResource {

enum ErrorCode {
    kNone = 0,
    kWrongMode = 8                // a read on a stream opened for writing  (reasoned name)
};

// src: RTTI (class key); only what this function needs
class StreamBase {
public:
    virtual ~StreamBase();
    virtual ErrorCode DoOpen() = 0;
    virtual void DoClose() = 0;
    virtual unsigned __int64 DoGetKey() const;
    virtual ErrorCode DoGetInfo(void* arInfo);

    bool QWriteable() const { return (iFlags & 1) != 0; }

    unsigned int uiTotalSize;     // 0x08
    unsigned int iFlags;          // 0x0c
};

class Stream : public StreamBase {
public:
    virtual void DoClone(void* arStream) const = 0;
    virtual ErrorCode DoRead(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& auiRead) const = 0;   // slot 6
    virtual ErrorCode DoReadAt(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos,
                               unsigned __int64& auiRead) const;                                                // slot 7

    ErrorCode Read(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& auiRead) const
    {
        if (QWriteable())
            return kWrongMode;
        return DoRead(apBuffer, auiBytes, auiRead);
    }

    ErrorCode ReadAt(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned __int64& auiRead) const
    {
        if (QWriteable())
            return kWrongMode;
        return DoReadAt(apBuffer, auiBytes, auiPos, auiRead);
    }
};

} // namespace BSResource

namespace BSResourceNiBinaryStreamPrivate {
    struct SBTraits {
    };
}

namespace BSResource {

// src: PC_PDB_2019 (layout)
template <class Traits>
struct StreamBuffer : public Traits {
    ErrorCode Fill(void*& apBuffer, unsigned __int64& auiAvailBytes);

    Stream& rStream;                      // 0x00
    unsigned __int64 uiStartPosInStream;  // 0x08
    unsigned __int64 uiEndPosInStream;    // 0x10
    unsigned __int64 uiPosInStream;       // 0x18
    unsigned int uiBufferSize;            // 0x20
    void* pBuffer;                        // 0x28
    unsigned int uiFlags;                 // 0x30
};

// src: PC_PDB_2019 0x141b94010
template <>
ErrorCode StreamBuffer<BSResourceNiBinaryStreamPrivate::SBTraits>::Fill(void*& apBuffer, unsigned __int64& auiAvailBytes)
{
    unsigned __int64 uimoved = 0;
    ErrorCode eResult = rStream.ReadAt(pBuffer, uiBufferSize, uiPosInStream, uimoved);
    if (eResult != kNone)
        eResult = rStream.Read(pBuffer, uiBufferSize, uimoved);
    auiAvailBytes = static_cast<unsigned int>(uimoved);
    apBuffer = pBuffer;
    if (uimoved) {
        uiStartPosInStream = uiPosInStream;
        uiPosInStream += uimoved;
        uiEndPosInStream = uiPosInStream;
    }
    return eResult;
}

} // namespace BSResource
}   // namespace f4m_141b94010

// @f4 0x141b940d0
namespace f4m_141b940d0 {
struct Stream_141b940d0
{
    virtual void S0();
    virtual void S1();
    virtual void S2();
    virtual void S3();
    virtual void S4();
    virtual void S5();
    virtual void S6();
    virtual void S7();
    virtual int Write(void* buffer, uint64_t size, uint64_t* written);
    uint32_t pad;
    uint32_t caps;
};

struct Obj_141b940d0
{
    Stream_141b940d0* stream;   // 0x00
    uint64_t lo;                // 0x08
    uint64_t hi;                // 0x10
    uint64_t cur;               // 0x18
    uint64_t pad20;
    void* buffer;               // 0x28
    uint32_t flags;             // 0x30

    int FUN_141b940d0();
};

int Obj_141b940d0::FUN_141b940d0()
{
    if (flags & 2)
    {
        if (lo >= cur || cur > hi)
            return 0;
        void* buf = buffer;
        Stream_141b940d0* s = stream;
        uint64_t written = 0;
        uint64_t size = cur - lo;
        if (s->caps & 1)
            return s->Write(buf, size, &written);
    }
    return 8;
}
}   // namespace f4m_141b940d0

// @f4 0x141b94170
namespace f4m_141b94170 {
namespace BSResource
{
    enum ErrorCode
    {
        EC_NONE = 0,
        EC_UNSUPPORTED = 8
    };

    enum SeekMode
    {
        SEEK_BEGIN = 0,
        SEEK_CURRENT = 1,
        SEEK_END = 2
    };

    class Stream
    {
    public:
        virtual ~Stream();
        virtual void DoClone(void* apOut) const;
        virtual ErrorCode DoOpen();
        virtual void DoClose();
        virtual uint64_t DoGetKey() const;
        virtual ErrorCode DoGetInfo(void* aInfo);
        virtual ErrorCode DoRead(void* apBuffer, uint64_t auiBytes, uint64_t& auiRead) const;
        virtual ErrorCode DoReadAt(void* apBuffer, uint64_t auiBytes, uint64_t auiPos, uint64_t& auiRead) const;
        virtual ErrorCode DoWrite(const void* apBuffer, uint64_t auiBytes, uint64_t& auiWritten) const;
        virtual ErrorCode DoSeek(int64_t aiOffset, SeekMode aeWhence, uint64_t& auiPos) const;

        uint32_t uiTotalSize;  // +0x8
        uint32_t iFlags;       // +0xc

        ErrorCode Read(void* apBuffer, uint64_t auiBytes, uint64_t& auiRead) const
        {
            if (iFlags & 1)
                return EC_UNSUPPORTED;
            return DoRead(apBuffer, auiBytes, auiRead);
        }
    };

    template <class Traits>
    class StreamBuffer : public Traits
    {
    public:
        ErrorCode LockAtRead(void*& apBuffer, unsigned __int64& auiAvailBytes, unsigned __int64 auiPosition);

        bool InBuffer(uint64_t auiPos) const
        {
            return auiPos >= uiStartPosInStream && auiPos < uiEndPosInStream;
        }

        Stream& rStream;              // +0x0
        uint64_t uiStartPosInStream;  // +0x8
        uint64_t uiEndPosInStream;    // +0x10
        uint64_t uiPosInStream;       // +0x18
        uint32_t uiBufferSize;        // +0x20
        void* pBuffer;                // +0x28
        uint32_t uiFlags;             // +0x30
    };
}

namespace BSResourceNiBinaryStreamPrivate
{
    struct SBTraits
    {
    };
}

// src: PC_PDB_2019 0x141b94170
template <>
BSResource::ErrorCode BSResource::StreamBuffer<BSResourceNiBinaryStreamPrivate::SBTraits>::LockAtRead(void*& apBuffer, unsigned __int64& auiAvailBytes, unsigned __int64 auiPosition)
{
    uiFlags |= 1;
    ErrorCode eResult = EC_NONE;
    if (uiEndPosInStream == uiStartPosInStream || !InBuffer(auiPosition))
    {
        uint64_t uiAligned = auiPosition - auiPosition % uiBufferSize;
        if (!InBuffer(uiAligned))
        {
            uint64_t uimoved = 0;
            if (!(rStream.iFlags & 1) && (eResult = rStream.DoReadAt(pBuffer, uiBufferSize, uiAligned, uimoved)) == EC_NONE)
            {
                if (uimoved)
                {
                    uiStartPosInStream = uiAligned;
                    uiEndPosInStream = uiPosInStream = uiAligned + uimoved;
                }
            }
            else
            {
                int64_t iOffset = uiAligned - uiPosInStream;
                if (iOffset)
                {
                    ErrorCode eSeek = rStream.DoSeek(iOffset, SEEK_CURRENT, uiPosInStream);
                    if (eSeek != EC_NONE)
                        return eSeek;
                }
                eResult = rStream.Read(pBuffer, uiBufferSize, uimoved);
                if (uimoved)
                {
                    uiStartPosInStream = uiPosInStream;
                    uiEndPosInStream = uiPosInStream = uiPosInStream + uimoved;
                }
                if (eResult != EC_NONE)
                    return eResult;
            }
        }
    }
    if (uiStartPosInStream < uiEndPosInStream && uiStartPosInStream <= auiPosition && auiPosition < uiEndPosInStream)
    {
        apBuffer = (char*)pBuffer + (auiPosition - uiStartPosInStream);
        auiAvailBytes = uiEndPosInStream - auiPosition;
    }
    else
    {
        auiAvailBytes = 0;
    }
    return eResult;
}
}   // namespace f4m_141b94170

// @f4 0x141b942e0
namespace f4m_141b942e0 {
typedef unsigned __int64 FilePosition;
template<class T> class BSTSmartPointer;

namespace BSResourceNiBinaryStreamPrivate {
struct SBTraits {};
}

namespace BSResource {
enum ErrorCode { kNone, kUnsupported = 8 };
enum SeekMode { kSet, kCurrent };
struct Info;
class StreamBase {
protected:
    unsigned totalSize;
    unsigned flags;
public:
    virtual ~StreamBase();
    virtual ErrorCode DoOpen();
    virtual void DoClose();
    virtual FilePosition DoGetKey() const;
    virtual ErrorCode DoGetInfo(Info&);
};

class Stream : public StreamBase {
public:
    virtual void DoClone(BSTSmartPointer<Stream>&) const;
    virtual ErrorCode DoRead(void*, FilePosition, FilePosition&) const;
    virtual ErrorCode DoReadAt(void*, FilePosition, FilePosition, FilePosition&) const;
    virtual ErrorCode DoWrite(const void*, FilePosition, FilePosition&) const;
    virtual ErrorCode DoSeek(__int64, SeekMode, FilePosition&) const;

    ErrorCode Write(const void* buffer, FilePosition length, FilePosition& written) const {
        return (flags & 1) ? DoWrite(buffer, length, written) : kUnsupported;
    }
    ErrorCode ReadAt(void* buffer, FilePosition length, FilePosition offset, FilePosition& moved) const {
        return (flags & 1) ? kUnsupported : DoReadAt(buffer, length, offset, moved);
    }
    ErrorCode Read(void* buffer, FilePosition length, FilePosition& moved) const {
        return (flags & 1) ? kUnsupported : DoRead(buffer, length, moved);
    }
};

template<class Traits> class StreamBuffer : public Traits {
    Stream& rStream;
    FilePosition uiStartPosInStream, uiEndPosInStream, uiPosInStream;
    unsigned uiBufferSize;
    void* pBuffer;
    unsigned uiFlags;
public:
    ErrorCode LockAtWrite(void*& apBuffer, FilePosition& auiAvailBytes, FilePosition auiPosition);
};

// src: PC_PDB_2019 0x141b942e0
template<> ErrorCode StreamBuffer<BSResourceNiBinaryStreamPrivate::SBTraits>::LockAtWrite(
    void*& apBuffer, FilePosition& auiAvailBytes, FilePosition auiPosition)
{
    ErrorCode result = kNone;
    uiFlags |= 1;
    if (auiPosition < uiStartPosInStream || uiEndPosInStream <= auiPosition) {
        if (uiStartPosInStream < uiPosInStream && uiPosInStream <= uiEndPosInStream) {
            FilePosition uiwrite = 0;
            result = rStream.Write(pBuffer, uiPosInStream - uiStartPosInStream, uiwrite);
        }
        if (result == kNone) {
            if (auiPosition != uiEndPosInStream) {
                FilePosition within = auiPosition % uiBufferSize;
                FilePosition uinewpos = auiPosition - within;
                __int64 distance = uinewpos - uiPosInStream;
                if (distance) {
                    result = rStream.DoSeek(distance, kCurrent, uiPosInStream);
                    if (result == kNone && within) {
                        FilePosition uimoved = 0;
                        result = rStream.ReadAt(pBuffer, uiBufferSize, uiPosInStream, uimoved);
                        if (result != kNone) {
                            result = rStream.Read(pBuffer, uiBufferSize, uimoved);
                            if (result == kNone && uimoved)
                                result = rStream.DoSeek(-static_cast<__int64>(uimoved), kCurrent, uinewpos);
                        }
                    }
                    uiStartPosInStream = uinewpos;
                    uiEndPosInStream = uinewpos + uiBufferSize;
                    uiPosInStream = auiPosition;
                }
            } else {
                uiStartPosInStream = uiPosInStream;
                uiEndPosInStream = uiStartPosInStream + uiBufferSize;
            }
        }
    }
    if (result == kNone) {
        if (uiStartPosInStream < uiEndPosInStream && uiStartPosInStream <= auiPosition &&
            auiPosition < uiEndPosInStream) {
            apBuffer = static_cast<char*>(pBuffer) + (auiPosition - uiStartPosInStream);
            auiAvailBytes = uiEndPosInStream - auiPosition;
        } else {
            auiAvailBytes = 0;
        }
    }
    return result;
}
}
}   // namespace f4m_141b942e0

// @f4 0x141b94510
namespace f4m_141b94510 {
namespace BSResourceNiBinaryStreamPrivate
{
    struct SBTraits // src: PC_PDB_2019 0x141b94510
    {
    };
}

template <class T, class RefCountPolicy> class BSTSmartPointer;
struct BSTSmartPointerIntrusiveRefCount;

namespace BSResource
{
    // src: PC_PDB_2019 0x141b94510. The enumerators describe the returned status.
    enum ErrorCode
    {
        kNone = 0,
        kUnsupported = 8
    };

    class Info;

    // src: RTTI. Member names describe stream metadata and operations.
    class StreamBase
    {
    public:
        virtual ~StreamBase();
        virtual ErrorCode DoOpen() = 0;
        virtual void DoClose() = 0;
        virtual uint64_t DoGetKey() const = 0;
        virtual ErrorCode DoGetInfo(Info&) const = 0;

    protected:
        enum { kWritable = 1 };
        unsigned int totalSize;
        unsigned int flags;
    };

    // src: RTTI. Virtual operation names come from the stream implementations.
    class Stream : public StreamBase
    {
    public:
        ErrorCode Read(void* buffer, uint64_t bytes, uint64_t& read) const
        {
            if (flags & kWritable)
                return kUnsupported;
            return DoRead(buffer, bytes, read);
        }

        ErrorCode ReadAt(void* buffer, uint64_t bytes, uint64_t position, uint64_t& read) const
        {
            if (flags & kWritable)
                return kUnsupported;
            return DoReadAt(buffer, bytes, position, read);
        }

    protected:
        virtual void DoClone(BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual ErrorCode DoRead(void*, uint64_t, uint64_t&) const = 0;
        virtual ErrorCode DoReadAt(void*, uint64_t, uint64_t, uint64_t&) const = 0;
    };

    // src: PC_PDB_2019 0x141b94510
    template <class Traits>
    struct StreamBuffer : Traits
    {
        ErrorCode ReadAt(void* apBuffer, uint64_t auiPosition, uint64_t auiBytes, uint64_t& auiRead);

        // src: PC_PDB_2019 0x141b94170
        ErrorCode LockAtRead(void*& apBuffer, uint64_t& auiAvailable, uint64_t auiPosition);

        enum Flags : unsigned int { kLocked = 1 }; // src: reasoned from the lock release.
        Stream& rStream;
        uint64_t uiStartPosInStream;
        uint64_t uiEndPosInStream;
        uint64_t uiPosInStream;
        unsigned int uiBufferSize;
        void* pBuffer;
        unsigned int uiFlags;
    };
}

// src: PC_PDB_2019 0x141b94510
template <>
BSResource::ErrorCode BSResource::StreamBuffer<BSResourceNiBinaryStreamPrivate::SBTraits>::ReadAt(
    void* apBuffer, uint64_t auiPosition, uint64_t auiBytes, uint64_t& auiRead)
{
    ErrorCode result = kNone;
    uint64_t bytesRead;
    if (uiBufferSize == 0)
        bytesRead = 0;
    else
    {
        uint64_t totalRead = 0;
        uint64_t uiread = 0;
        // Q14: Keep the buffer address and size together as the lock outputs.
        struct BufferView
        {
            uint64_t size;
            void* data;
        };
        BufferView buffered;
        buffered.size = 0;
        buffered.data = 0;
        result = LockAtRead(buffered.data, buffered.size, auiPosition);
        uint64_t uiavail = buffered.size;
        uiread = uiavail < auiBytes ? uiavail : auiBytes;

        if (result == kNone)
        {
            const void* psrc = buffered.data;
            do
            {
                if (!uiread || !auiBytes)
                    break;

                if (uiavail)
                {
                    memcpy_s(apBuffer, static_cast<unsigned int>(auiBytes), psrc, uiread);
                    apBuffer = static_cast<unsigned char*>(apBuffer) + uiread;
                    totalRead += uiread;
                    auiBytes -= uiread;
                    uiavail = 0;
                }
                else if (auiBytes >= uiBufferSize)
                {
                    uint64_t alignedBytes = auiBytes - auiBytes % uiBufferSize;
                    result = rStream.ReadAt(apBuffer, alignedBytes, uiPosInStream, uiread);
                    if (result != kNone)
                        result = rStream.Read(apBuffer, alignedBytes, uiread);
                    uiPosInStream += uiread;
                    apBuffer = static_cast<unsigned char*>(apBuffer) + uiread;
                    totalRead += uiread;
                    auiBytes -= uiread;
                }
                else
                {
                    buffered.size = 0;
                    result = rStream.ReadAt(pBuffer, uiBufferSize, uiPosInStream, buffered.size);
                    if (result != kNone)
                        result = rStream.Read(pBuffer, uiBufferSize, buffered.size);
                    psrc = pBuffer;
                    uiavail = static_cast<unsigned int>(buffered.size);
                    if (buffered.size)
                    {
                        uiStartPosInStream = uiPosInStream;
                        uiPosInStream += buffered.size;
                        uiEndPosInStream = uiPosInStream;
                    }
                    uiread = uiavail < auiBytes ? uiavail : auiBytes;
                }
            } while (result == kNone);
        }

        uiFlags &= ~kLocked;
        bytesRead = totalRead;
    }
    auiRead = bytesRead;
    return result;
}
}   // namespace f4m_141b94510

// @f4 0x141b947b0
namespace f4m_141b947b0 {
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer;
namespace BSResourceNiBinaryStreamPrivate {
struct SBTraits {};
}
namespace BSResource {
enum ErrorCode { kNone, kUnsupported = 8 };
class Info;
class StreamBase {
public:
    virtual ~StreamBase();
    virtual ErrorCode DoOpen() = 0;
    virtual void DoClose() = 0;
    virtual uint64_t DoGetKey() const;
    virtual ErrorCode DoGetInfo(Info&);
    uint32_t totalSize;
    uint32_t flags;
};
class Stream : public StreamBase {
public:
    virtual void DoClone(BSTSmartPointer<Stream>&) const = 0;
    virtual ErrorCode DoRead(void*, uint64_t, uint64_t&) const = 0;
    virtual ErrorCode DoReadAt(void*, uint64_t, uint64_t, uint64_t&) const;
    virtual ErrorCode DoWrite(const void*, uint64_t, uint64_t&) const = 0;
};
template<class Traits>
struct StreamBuffer : Traits {
    ErrorCode LockAtWrite(void*&, uint64_t&, uint64_t);
    ErrorCode WriteAt(const void*, uint64_t, uint64_t, uint64_t&);
    Stream& rStream;
    uint64_t uiStartPosInStream;
    uint64_t uiEndPosInStream;
    uint64_t uiPosInStream;
    uint32_t uiBufferSize;
    void* pBuffer;
    uint32_t uiFlags;
};

template<>
// src: PC_PDB_2019 0x141b947b0
ErrorCode StreamBuffer<BSResourceNiBinaryStreamPrivate::SBTraits>::WriteAt(
    const void* apBuffer, uint64_t auiPosition, uint64_t auiBytes, uint64_t& auiwrite)
{
    void*& buffer = pBuffer;
    // Q14: use one current-position reference across the lock and writes.
    uint64_t& position = uiPosInStream;
    uint64_t uiwritten = 0;
    uint64_t uiwrite = 0;
    void* pdest;
    const char* src = static_cast<const char*>(apBuffer);
    uint64_t remaining = auiBytes;
    uint64_t available;
    ErrorCode result;
    // Q14: the lock output ends before the separate flush output exists.
    {
        uint64_t uiavail = 0;
        pdest = 0;
        result = LockAtWrite(pdest, uiavail, auiPosition);
        if (result == kNone)
            available = uiavail;
    }
    if (result == kNone) {
        void* dest = pdest;
        do {
            if (!remaining)
                break;
            if (available) {
                uiwrite = available < remaining ? available : remaining;
                memcpy_s(dest, static_cast<uint32_t>(available), src, uiwrite);
                position += uiwrite;
                src += uiwrite;
                uiwritten += uiwrite;
                remaining -= uiwrite;
                available -= static_cast<uint32_t>(uiwrite);
            } else {
                uint64_t flushed = 0;
                result = (rStream.flags & 1) ? rStream.DoWrite(buffer, uiBufferSize, flushed) : kUnsupported;
                uiStartPosInStream = position;
                available = uiBufferSize;
                uiEndPosInStream = uiStartPosInStream + available;
                if (result == kNone && remaining >= available) {
                    uint64_t aligned = remaining - remaining % available;
                    if (aligned) {
                        result = (rStream.flags & 1) ? rStream.DoWrite(src, aligned, uiwrite) : kUnsupported;
                        if (result == kNone) {
                            position += uiwrite;
                            src += uiwrite;
                            uiwritten += uiwrite;
                            remaining -= uiwrite;
                            if (uiwrite == aligned) {
                                uiStartPosInStream = position;
                                uiEndPosInStream = uiStartPosInStream + uiBufferSize;
                                available = uiBufferSize;
                            } else {
                                uiStartPosInStream = position - position % uiBufferSize;
                                uiEndPosInStream = uiStartPosInStream + uiBufferSize;
                                available = static_cast<uint32_t>(uiEndPosInStream - position);
                            }
                        }
                    }
                }
                const uint64_t offset = position - uiStartPosInStream;
                dest = offset + static_cast<char*>(buffer);
            }
        } while (result == kNone);
    }
    uiFlags &= ~1u;
    auiwrite = uiwritten;
    return result;
}
}
}   // namespace f4m_141b947b0

// @f4 0x141b94970
namespace f4m_141b94970 {
// Deletes a reference-counted object (its scalar deleting destructor, when there is an object).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (NiRefObject); slots 00-01 and the count after CommonLibF4 NiRefObject.h
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void FUN_141b94970();   // NiRefObject::DeleteThis (src: CommonLibF4 NiRefObject.h, slot 01)

    uint32_t refCount;   // 008
};

void NiRefObject::FUN_141b94970()
{
    delete this;
}
}   // namespace f4m_141b94970

// @f4 0x141b94990
namespace f4m_141b94990 {
class BGSRetargetOnDeleteExtraData;

BGSRetargetOnDeleteExtraData* FUN_141b94990(BGSRetargetOnDeleteExtraData* self)
{
    return self;
}
}   // namespace f4m_141b94990

// @f4 0x141b949a0
namespace f4m_141b949a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8;
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20;
};

void FUN_141b10830(void*, void*, int);
unsigned char FUN_141b94ff0(Object2*, void*, unsigned int, void*, void*, void*);
void FUN_141b95bf0(Object2*);

void FUN_141b949a0(void* apArg1, void* apArg2, Object* apArg3)
{
    void* tmp;
    uint32_t tmp2;
    char tmp3;
    tmp = apArg1;
    Object2* sub = (Object2*)&apArg3->m8;
    FUN_141b10830(&tmp2, apArg1, 0);
    int value2 = tmp2;
    if (0 == (FUN_141b94ff0(sub, sub->m20, tmp2, &tmp, &apArg2, &tmp3)))
    {
        do
        {
            FUN_141b95bf0(sub);
        } while (0 == (FUN_141b94ff0(sub, sub->m20, value2, &tmp, &apArg2, &tmp3)));
    }
}
}   // namespace f4m_141b949a0

// @f4 0x141b94a40
namespace f4m_141b94a40 {
class BSPortal;

// src: RTTI (slot 27 of BSPortal's vtable, shared with 30 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141b94a40(BSPortal* object)
{
}
}   // namespace f4m_141b94a40

// @f4 0x141b94a50
namespace f4m_141b94a50 {
class BSPortal;

// src: RTTI (slot 28 of BSPortal's vtable, shared with 30 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141b94a50(BSPortal* object)
{
}
}   // namespace f4m_141b94a50

// @f4 0x141b94a60
namespace f4m_141b94a60 {
// Registers an object with a stream for saving.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject;

// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual size_t DoWrite(const void* buffer, size_t bytes);   // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

class BSFixedString;

// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x398];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiObject)
class NiObject
{
public:
    virtual ~NiObject();
    bool FUN_141b94a60(NiStream& stream);   // NiObject::RegisterStreamables (src: CommonLibF4 NiObject.h, slot 1D)
};

bool NiObject::FUN_141b94a60(NiStream& stream)
{
    return stream.RegisterSaveObject(this);
}
}   // namespace f4m_141b94a60

// @f4 0x141b94a80
namespace f4m_141b94a80 {
class BSPortal;

// src: RTTI (slot 30 of BSPortal's vtable, shared with 30 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141b94a80(BSPortal* object)
{
}
}   // namespace f4m_141b94a80

// @f4 0x141b94a90
namespace f4m_141b94a90 {
// Two objects are equal at this level when the other exists and both have the same runtime type name.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: CommonLibF4 NiRTTI.h
class NiRTTI
{
public:
    const char* name;
    const NiRTTI* baseRTTI;
};
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody();
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    bool FUN_141b94a90(NiObject* object);   // NiObject::IsEqual itself (src: CommonLibF4 NiObject.h, slot 0x1F)

    unsigned char unknown008[0x8];
};


bool NiObject::FUN_141b94a90(NiObject* object)
{
    if (!object)
        return false;
    const char* otherName = object->GetRTTI()->name;
    if (strcmp(GetRTTI()->name, otherName) != 0)
        return false;
    return true;
}
}   // namespace f4m_141b94a90

// @f4 0x141b94be0
namespace f4m_141b94be0 {
struct FUN_141b94be0_Object;

typedef void* (FUN_141b94be0_Method)(FUN_141b94be0_Object*, void*);

struct FUN_141b94be0_Vtable {
    uint8_t unk00[0xd0];
    FUN_141b94be0_Method* method_d0;
    uint8_t unk_d8[0x100 - 0xd8];
    FUN_141b94be0_Method* method_100;
};

struct FUN_141b94be0_Object {
    FUN_141b94be0_Vtable* vtable;
};

extern "C" void* FUN_141b94be0(FUN_141b94be0_Object* self, void* arg)
{
    FUN_141b94be0_Vtable* vtable = self->vtable;
    void* result = vtable->method_d0(self, arg);
    FUN_141b94be0_Vtable* vtable2 = self->vtable;
    vtable2->method_100(self, arg);
    return result;
}
}   // namespace f4m_141b94be0

// @f4 0x141b94c30
namespace f4m_141b94c30 {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

class NiObject;

struct CloneMap {
	struct Entry {
		NiObject* key;
		NiObject* value;
		Entry* next;
	};
	Entry* find(Entry* apEntries, unsigned int auiHash, NiObject* const* apKey) const
	{
		Entry* result = 0;
		if (apEntries) {
			Entry* e = &apEntries[auiHash & (capacity - 1)];
			if (e && e->next) {
				do {
					if (e->key == *apKey) {
						result = e;
						break;
					}
					e = e->next;
				} while (e && e != sentinel);
			}
		}
		return result;
	}
	static unsigned int CalcHash(NiObject* key)
	{
		unsigned int hash;
		BSCRC32::GenerateCRC(hash, (unsigned __int64)key, 0);
		return hash;
	}
	bool GetAt(NiObject* const& key, NiObject*& value) const
	{
		Entry* e = find(entries, CalcHash(key), &key);
		bool found = e != 0;
		if (found)
			value = e->value;
		return found;
	}

	unsigned int pad00;
	unsigned int capacity;
	unsigned __int64 pad08;
	Entry* sentinel;
	unsigned __int64 pad18;
	Entry* entries;
};
struct NiCloningProcess {
	void* pad00;
	CloneMap cloneMap;
};

class NiObject {
public:
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual void v5();
	virtual void v6();
	virtual void v7();
	virtual void v8();
	virtual void v9();
	virtual void v10();
	virtual void v11();
	virtual void v12();
	virtual void v13();
	virtual void v14();
	virtual void v15();
	virtual void v16();
	virtual void v17();
	virtual void v18();
	virtual void v19();
	virtual void v20();
	virtual void v21();
	virtual void v22();
	virtual void v23();
	virtual void v24();
	virtual void v25();
	virtual NiObject* CreateClone(NiCloningProcess& kCloning);
	NiObject* CreateSharedClone(NiCloningProcess& kCloning);
};

// src: PC_PDB_2019 0x141b94c30
NiObject* NiObject::CreateSharedClone(NiCloningProcess& kCloning)
{
	NiObject* pClone;
	if (kCloning.cloneMap.GetAt(this, pClone))
		return pClone;
	return CreateClone(kCloning);
}
}   // namespace f4m_141b94c30

// @f4 0x141b94ce0
namespace f4m_141b94ce0 {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

class NiObject;

struct NoOpPreviousValueFunctor
{
};

struct ProcessMapKernel_141b94ce0
{
    char pad00[0x20];
    void* pEntries;                 // 0x20
};

struct NiCloningProcess
{
    char pad00[0x38];
    ProcessMapKernel_141b94ce0 kProcessMap;     // kernel of m_kProcessMap
};

// BSTScatterTableKernel<...NiObject*,bool...>::SetAt<NoOpPreviousValueFunctor>
bool FUN_141b95160(ProcessMapKernel_141b94ce0* apTable, void* apEntries, unsigned int auiHash, NiObject* const* apKey, const bool* apValue, NoOpPreviousValueFunctor* apFunctor);
// BSTScatterTableBase<...>::Rehash (grow)
void FUN_141b95d00(ProcessMapKernel_141b94ce0* apTable);

class NiObject
{
public:
    virtual void ProcessClone(NiCloningProcess& kCloning);
};

// src: PC_PDB_2019 0x141b94ce0
void NiObject::ProcessClone(NiCloningProcess& kCloning)
{
    ProcessMapKernel_141b94ce0* pTable = &kCloning.kProcessMap;
    NiObject* pKey = this;
    bool bValue = true;
    NoOpPreviousValueFunctor kFunctor;
    unsigned int uiCRC;
    BSCRC32::GenerateCRC(uiCRC, (unsigned __int64)pKey, 0);
    unsigned int uiHash = uiCRC;
    if (!FUN_141b95160(pTable, pTable->pEntries, uiHash, &pKey, &bValue, &kFunctor))
    {
        do
        {
            FUN_141b95d00(pTable);
        } while (!FUN_141b95160(pTable, pTable->pEntries, uiHash, &pKey, &bValue, &kFunctor));
    }
}
}   // namespace f4m_141b94ce0

// @f4 0x141b94d80
namespace f4m_141b94d80 {
extern const unsigned char DAT_142e14428[];

struct NiObject;

template <class T>
struct NiPointer
{
    T* m_pObject;
};

struct NiObject
{
    virtual void Unused0();
    virtual void DeleteThis();
    long m_uiRefCount;

    void CreateDeepCopy(NiPointer<NiObject>& aspObject); // src: PC_PDB_2019 0x141b94d80
};

struct DeepCopyStream_141b94d80
{
    const void* vtable;
    unsigned char unk08[0x358];
    NiObject** topObject;
    unsigned char unk368[0x398];
};

void FUN_141bb8f90(DeepCopyStream_141b94d80* stream);
void FUN_141bb92f0(DeepCopyStream_141b94d80* stream, NiObject* source);
void FUN_141bb9770(DeepCopyStream_141b94d80* stream, void** buffer, unsigned __int64* size);
void FUN_141bb9730(DeepCopyStream_141b94d80* stream, void* buffer, unsigned __int64 size);
void FUN_141bb91c0(DeepCopyStream_141b94d80* stream);
void FUN_141b3d920(void* ptr);

void NiObject::CreateDeepCopy(NiPointer<NiObject>& aspObject)
{
    DeepCopyStream_141b94d80 stream;
    FUN_141bb8f90(&stream);
    stream.vtable = DAT_142e14428;
    FUN_141bb92f0(&stream, this);

    void* buffer = nullptr;
    unsigned __int64 uiBufferSize = 0;
    FUN_141bb9770(&stream, &buffer, &uiBufferSize);
    FUN_141bb9730(&stream, buffer, uiBufferSize);

    NiObject* copy = *stream.topObject;
    if (copy)
        _InterlockedIncrement(&copy->m_uiRefCount);

    FUN_141b3d920(buffer);

    NiObject* previous = aspObject.m_pObject;
    if (previous != copy)
    {
        if (copy)
            _InterlockedIncrement(&copy->m_uiRefCount);
        aspObject.m_pObject = copy;
        if (previous)
        {
            uint32_t newRefCount = _InterlockedDecrement(&previous->m_uiRefCount);
            if (newRefCount == 0)
                previous->DeleteThis();
        }
    }

    if (copy)
    {
        uint32_t newRefCount = _InterlockedDecrement(&copy->m_uiRefCount);
        if (newRefCount == 0)
            copy->DeleteThis();
    }

    FUN_141bb91c0(&stream);
}
}   // namespace f4m_141b94d80

// @f4 0x141b94e70
namespace f4m_141b94e70 {
class BGSRetargetOnDeleteExtraData;

void FUN_141b94e70(BGSRetargetOnDeleteExtraData*)
{
}
}   // namespace f4m_141b94e70

// @f4 0x141b94e80
namespace f4m_141b94e80 {
class BGSRetargetOnDeleteExtraData;

bool FUN_141b94e80(const BGSRetargetOnDeleteExtraData*)
{
    return false;
}
}   // namespace f4m_141b94e80

// @f4 0x141b94e90
namespace f4m_141b94e90 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
};


void FUN_141b94e90(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s2();
    return;
}
}   // namespace f4m_141b94e90

// @f4 0x141b94ea0
namespace f4m_141b94ea0 {
class BGSRetargetOnDeleteExtraData;

int FUN_141b94ea0(const BGSRetargetOnDeleteExtraData*)
{
    return 0;
}
}   // namespace f4m_141b94ea0

// @f4 0x141b94eb0
namespace f4m_141b94eb0 {
class BGSRetargetOnDeleteExtraData;

int FUN_141b94eb0(const BGSRetargetOnDeleteExtraData*)
{
    return 0;
}
}   // namespace f4m_141b94eb0

// @f4 0x141b94ec0
namespace f4m_141b94ec0 {
class BGSRetargetOnDeleteExtraData;

void FUN_141b94ec0(BGSRetargetOnDeleteExtraData*)
{
}
}   // namespace f4m_141b94ec0

// @f4 0x141b94ed0
namespace f4m_141b94ed0 {
class BGSRetargetOnDeleteExtraData;

int FUN_141b94ed0(const BGSRetargetOnDeleteExtraData*)
{
    return 0;
}
}   // namespace f4m_141b94ed0

// @f4 0x141b94ee0
namespace f4m_141b94ee0 {
extern unsigned char DAT_142c4cc38[];
extern volatile long DAT_145c08e70;
extern unsigned char DAT_142e142c8[];

uint64_t FUN_141b94ee0(uint64_t arg1)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4cc38);
    _InterlockedIncrement(&DAT_145c08e70);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e142c8);
    return arg1;
}
}   // namespace f4m_141b94ee0

// @f4 0x141b94f10
namespace f4m_141b94f10 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_141b94f10: hash a 64-bit value with the supplied seed.
uint32_t FUN_141b94f10(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_141b94f10

// @f4 0x141b94f30
namespace f4m_141b94f30 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_141b94f30(Key** key, int flags, Context* context)
{
    Handle handle;
    FUN_141b10830(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_141b94f30

// @f4 0x141b94f50
namespace f4m_141b94f50 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool FUN_141b94f50(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::FUN_141b94f50(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_141b94f50

// @f4 0x141b94fc0
namespace f4m_141b94fc0 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;
};

// The reader's stream sits at +0x398.  src: reasoned name
struct Reader {
    char unknown000[0x398];
    Stream* stream;

    void FUN_141b94fc0(void* buffer);
};

// Reads 4 bytes and moves the stream on by what was read.
void Reader::FUN_141b94fc0(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 4);
}
}   // namespace f4m_141b94fc0

// @f4 0x141b94ff0
namespace f4m_141b94ff0 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* FUN_141b95a00(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_141b94ff0(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_141b94ff0(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = FUN_141b95a00(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141b94ff0
