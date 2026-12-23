// src/f4staging/f4blk_141b80000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>

// @f4 0x141b87220
namespace f4m_141b87220 {
struct Object
{
    uint32_t value;
};

uint32_t FUN_141b47a60(Object* object, void* source, uint32_t flag, void* context);

uint32_t FUN_141b87220(Object* object, void* source, void* context)
{
    uint32_t result = FUN_141b47a60(object, source, 1, context);
    object->value &= 0x80000000;
    object->value |= result;
    switch (result)
    {
    case 0:
        return 0;
    case 1:
        return 3;
    case 2:
        return 1;
    case 4:
        return 2;
    default:
        return 3;
    }
}
}   // namespace f4m_141b87220

// @f4 0x141b87410
namespace f4m_141b87410 {
struct RequestQueue;
struct RequestContext;
struct RequestSource;
struct RequestTarget;
struct RequestOptions;

bool FUN_141b48150(RequestContext* context, RequestQueue* queue, RequestSource* source,
                   RequestTarget* target, uint32_t flags, const RequestOptions* options);
void FUN_141b48050();

extern __declspec(thread) bool DAT_146a8c9d8;
extern __declspec(thread) uint32_t DAT_146a8c9dc;

struct RequestOwner
{
    unsigned char ownerState[0x58];
    RequestQueue* queueStorage;

    uint32_t FUN_141b87410(RequestSource* source, RequestTarget* target, uint32_t flags,
                           RequestContext* context);
};

uint32_t RequestOwner::FUN_141b87410(RequestSource* source, RequestTarget* target, uint32_t flags,
                                    RequestContext* context)
{
    RequestQueue* queue = reinterpret_cast<RequestQueue*>(&queueStorage);
    if (FUN_141b48150(context, queue, source, target, flags, 0))
    {
        if (DAT_146a8c9d8)
        {
            FUN_141b48050();
            return 0;
        }
        ++DAT_146a8c9dc;
    }
    return 0;
}
}   // namespace f4m_141b87410

// @f4 0x141b874f0
namespace f4m_141b874f0 {
struct Obj_141b874f0
{
	char pad[0x38];
	int32_t id;     // 0x38
};

void FUN_141b48800(int32_t* value);

bool FUN_141b874f0(Obj_141b874f0* self)
{
	int32_t id = self->id;
	int32_t scratch = -1;
	FUN_141b48800(&scratch);
	return id != -1;
}
}   // namespace f4m_141b874f0

// @f4 0x141b87530
namespace f4m_141b87530 {
struct Object
{
    uint32_t value;
};

uint32_t FUN_141b477e0();

uint32_t FUN_141b87530(Object* object)
{
    uint32_t result = FUN_141b477e0();
    object->value &= 0x80000000;
    object->value |= result;
    switch (result)
    {
    case 0:
        return 0;
    case 1:
        return 3;
    case 2:
        return 1;
    case 4:
        return 2;
    default:
        return 3;
    }
}
}   // namespace f4m_141b87530

// @f4 0x141b87580
namespace f4m_141b87580 {
namespace BSSystemFileStreamer {
struct ID {
    unsigned int uiID;
};
}

namespace BSResource {
namespace {
struct LooseFileSBTraits;
}
}

class BSSystemFile {
public:
    enum ErrorCode : int {};

private:
    friend struct BSResource::LooseFileSBTraits;

    ErrorCode DoRead(void* apBuffer, uint64_t auiBytes, uint64_t& auiRead) const;

    unsigned int uiFlags;
};

namespace BSResource {
enum ErrorCode : int {};

namespace {
struct LooseFileSBTraits {
    BSSystemFileStreamer::ID uiUnknown00;  // meaning unknown

    ErrorCode ReadAt(BSSystemFile& arStream, void* apBuffer, uint64_t auiBytes, uint64_t auiPos, uint64_t& auiRead);

    // @f4-second-body 0x141b87530
    static ErrorCode Read(BSSystemFile& arStream, void* apBuffer, uint64_t auiBytes, uint64_t& auiRead)
    {
        const BSSystemFile::ErrorCode fileResult = arStream.DoRead(apBuffer, auiBytes, auiRead);
        arStream.uiFlags = (arStream.uiFlags & 0x80000000u) | fileResult;
        ErrorCode result;
        switch (fileResult) {
        case 0: result = static_cast<ErrorCode>(0); break;
        case 1: result = static_cast<ErrorCode>(3); break;
        case 2: result = static_cast<ErrorCode>(1); break;
        case 4: result = static_cast<ErrorCode>(2); break;
        default: result = static_cast<ErrorCode>(3); break;
        }
        return result;
    }
};
}

template<class Traits>
struct StreamBuffer : Traits {
    BSSystemFile& rStream;
    uint64_t uiStartPosInStream;
    uint64_t uiEndPosInStream;
    uint64_t uiPosInStream;
    unsigned int uiBufferSize;
    void* pBuffer;
    unsigned int uiFlags;

    ErrorCode Fill(void*& apBuffer, uint64_t& auiBytes);
    ErrorCode LockAtRead(void*& apBuffer, uint64_t& auiAvailBytes, uint64_t auiPosition);
    ErrorCode ReadAt(void* apBuffer, uint64_t auiPosition, uint64_t auiBytes, uint64_t& auiRead);
};

// @f4-second-body 0x141b86a30
template<class Traits>
inline ErrorCode StreamBuffer<Traits>::Fill(void*& apBuffer, uint64_t& auiBytes)
{
    uint64_t bytesRead = 0;
    ErrorCode result = Traits::ReadAt(rStream, pBuffer, uiBufferSize, uiPosInStream, bytesRead);
    if (result)
        result = Traits::Read(rStream, pBuffer, uiBufferSize, bytesRead);
    auiBytes = static_cast<unsigned int>(bytesRead);
    apBuffer = pBuffer;
    if (bytesRead) {
        uiStartPosInStream = uiPosInStream;
        uiPosInStream += bytesRead;
        uiEndPosInStream = uiPosInStream;
    }
    return result;
}

// src: PC_PDB_2019 0x141b87580
template<>
ErrorCode StreamBuffer<LooseFileSBTraits>::ReadAt(void* apBuffer, uint64_t auiPosition, uint64_t auiBytes, uint64_t& auiRead)
{
    ErrorCode result = static_cast<ErrorCode>(0);
    if (!uiBufferSize) {
        auiRead = 0;
    } else {
        uint64_t bytesRead = 0;
        uint64_t uiread = 0;
        uint64_t uiavail;
        void* source;
        {
            uint64_t available = 0;
            source = 0;
            result = LockAtRead(source, available, auiPosition);
            uiavail = available;
        }
        uiread = uiavail < auiBytes ? uiavail : auiBytes;
        if (!result) {
            void* psrc = source;
            do {
                if (!uiread || !auiBytes)
                    break;

                if (uiavail) {
                    memcpy_s(apBuffer, static_cast<unsigned int>(auiBytes), psrc, uiread);
                    apBuffer = static_cast<char*>(apBuffer) + uiread;
                    bytesRead += uiread;
                    auiBytes -= uiread;
                    uiavail = 0;
                } else if (auiBytes >= uiBufferSize) {
                    const uint64_t directBytes = auiBytes - auiBytes % uiBufferSize;
                    result = LooseFileSBTraits::ReadAt(rStream, apBuffer, directBytes, uiPosInStream, uiread);
                    if (result)
                        result = LooseFileSBTraits::Read(rStream, apBuffer, directBytes, uiread);
                    uiPosInStream += uiread;
                    apBuffer = static_cast<char*>(apBuffer) + uiread;
                    bytesRead += uiread;
                    auiBytes -= uiread;
                } else {
                    result = Fill(psrc, uiavail);
                    uiread = uiavail < auiBytes ? uiavail : auiBytes;
                }
            } while (!result);
        }

        uiFlags &= ~1u;
        auiRead = bytesRead;
    }

    return result;
}
}
}   // namespace f4m_141b87580

// @f4 0x141b87910
namespace f4m_141b87910 {
extern "C" {
    
    int32_t FUN_141b47ad0();
}














void FUN_141b87910(int32_t* out_val) {
    int32_t result = FUN_141b47ad0();
    
    
    out_val[0] &= 0x80000000;
    
    
    out_val[0] |= result;
}
}   // namespace f4m_141b87910

// @f4 0x141b87930
namespace f4m_141b87930 {
// src: PC_PDB_2019 0x141b87930 (LooseFileAsyncBase::StartPacketAlignedBufferedRead in BSResource/BSResourceLooseFiles.cpp)

// Stand-in declarations for the types this function needs; include/ does not define them yet.

// src: PC_PDB_2019 (BSSystemFile)
class BSSystemFile
{
public:
    unsigned int uiFlags;   // 0x00
    void* hFile;            // 0x08
};

namespace BSResource
{
enum ErrorCode
{
    RESOURCE_NONE = 0,
    RESOURCE_NOT_EXIST = 1,
    RESOURCE_INVALID_PATH = 2,
    RESOURCE_FILE_ERROR = 3,
    RESOURCE_INVALID_TYPE = 4,
    RESOURCE_MEMORY_ERROR = 5
};

namespace AsyncStream
{
// src: PC_PDB_2019 (BSResource::AsyncStream::PacketAlignedBuffer)
struct PacketAlignedBuffer
{
    unsigned __int64 uiResultOffset;   // 0x00
    unsigned int uiBufferSize;         // 0x08
    void* pPacketBuffer;               // 0x10
    unsigned int uiDataRequestSize;    // 0x18
    unsigned int uiDataSize;           // 0x1c
    void* pDataStart;                  // 0x20
};
}

namespace
{
// The asynchronous reads of a loose file.
class LooseFileAsyncBase
{
public:
    ErrorCode StartRead(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiOffset, const BSSystemFile& arFile) const;
    ErrorCode StartPacketAlignedBufferedRead(AsyncStream::PacketAlignedBuffer* apBuffer, unsigned __int64 auiBytes,
                                             unsigned __int64 auiOffset, const BSSystemFile& arFile,
                                             unsigned int auiMinPacketSize) const;

    unsigned char pad00[0x60];
    mutable AsyncStream::PacketAlignedBuffer* pPendingBuffer;   // 0x60
};

// Starts a read of whole packets that covers the requested bytes, into the buffer's packet buffer.
ErrorCode LooseFileAsyncBase::StartPacketAlignedBufferedRead(AsyncStream::PacketAlignedBuffer* apBuffer, unsigned __int64 auiBytes,
                                                             unsigned __int64 auiOffset, const BSSystemFile& arFile,
                                                             unsigned int auiMinPacketSize) const
{
    unsigned __int64 uiPacketMask = auiMinPacketSize - 1ui64;
    apBuffer->uiDataRequestSize = (unsigned int)auiBytes;
    unsigned __int64 uiLead = auiOffset & uiPacketMask;
    unsigned __int64 uiReadOffset = auiOffset - uiLead;
    unsigned __int64 uiReadSize = (uiLead + uiPacketMask + auiBytes) & (0 - (unsigned __int64)auiMinPacketSize);
    apBuffer->uiResultOffset = uiReadOffset;
    apBuffer->uiDataSize = 0;
    ErrorCode eResult = RESOURCE_MEMORY_ERROR;
    if (apBuffer->uiBufferSize >= uiReadSize)
    {
        apBuffer->pDataStart = (char*)apBuffer->pPacketBuffer + uiLead;
        eResult = StartRead(apBuffer->pPacketBuffer, uiReadSize, uiReadOffset, arFile);
        pPendingBuffer = apBuffer;
    }
    else
    {
        pPendingBuffer = 0;
    }
    return eResult;
}
}
}
}   // namespace f4m_141b87930

// @f4 0x141b879c0
namespace f4m_141b879c0 {
// src: PC_PDB_2019 0x141b879c0 (BSResource/BSResourceLooseFiles.cpp)

// Called back when an asynchronous read of a BSSystemFile completes.  src: PC_PDB_2019 (mangled DoReadAsync)
class BSSystemFileAsyncFunctor
{
public:
    virtual ~BSSystemFileAsyncFunctor();
};

// src: PC_PDB_2019 (layout from the pack)
class BSSystemFile
{
public:
    enum ErrorCode
    {
        kErrorNone = 0,
        kErrorNotExist = 1,
        kErrorInvalidPath = 2,
        kErrorFileError = 3,
        kErrorInvalidType = 4
    };

    ErrorCode ReadAsync(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiOffset, BSSystemFileAsyncFunctor& arFunctor) const
    {
        ErrorCode eResult = DoReadAsync(apBuffer, auiBytes, auiOffset, arFunctor);
        uiFlags &= 0x80000000;
        uiFlags |= eResult;
        return eResult;
    }

private:
    ErrorCode DoReadAsync(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiOffset, BSSystemFileAsyncFunctor& arFunctor) const;

public:
    mutable unsigned int uiFlags;   // 00
    void* hFile;                    // 08
};

// src: PC_PDB_2019 (mangled names of ReadAtAsync / AsyncParams::Reset)
namespace BSSystemFileStreamer
{
    struct ID
    {
        unsigned int uiValue;
    };

    struct AsyncParams
    {
        AsyncParams& Reset(unsigned int auiPriority, bool abHighPriority);

        char unk00[0x20];
    };

    BSSystemFile::ErrorCode ReadAtAsync(const BSSystemFile* apFile, const ID& arID, void* apBuffer, unsigned __int64 auiBytes,
                                        unsigned __int64 auiOffset, AsyncParams& arParams);
}

namespace BSResource
{
    enum ErrorCode
    {
        RC_OK = 0,
        RC_INVALID_PATH = 1,
        RC_INVALID_TYPE = 2,
        RC_FILE_ERROR = 3
    };

    namespace
    {
        // src: PC_PDB_2019 (class name from the symbol)
        class LooseFileAsyncBase : public BSSystemFileAsyncFunctor
        {
        public:
            ErrorCode StartRead(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiOffset, const BSSystemFile& arFile) const;

            char unk08[0x38 - 0x08];
            mutable BSSystemFileStreamer::AsyncParams kParams;   // 38
            BSSystemFileStreamer::ID kStreamerID;                // 58
            char unk5c[0x68 - 0x5c];
            mutable bool bStreamed;                              // 68
        };

        // Maps a BSSystemFile error onto a BSResource one.
        inline ErrorCode ConvertError(BSSystemFile::ErrorCode aeError)
        {
            switch (aeError)
            {
            case BSSystemFile::kErrorNone:
                return RC_OK;
            case BSSystemFile::kErrorNotExist:
                return RC_FILE_ERROR;
            case BSSystemFile::kErrorInvalidPath:
                return RC_INVALID_PATH;
            case BSSystemFile::kErrorInvalidType:
                return RC_INVALID_TYPE;
            default:
                return RC_FILE_ERROR;
            }
        }

        // Starts the read through the file streamer; if the streamer refuses it, reads the file asynchronously itself.
        ErrorCode LooseFileAsyncBase::StartRead(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiOffset, const BSSystemFile& arFile) const
        {
            BSSystemFile::ErrorCode eError = BSSystemFileStreamer::ReadAtAsync(&arFile, kStreamerID, apBuffer, auiBytes, auiOffset, kParams.Reset(0, true));
            if (eError == BSSystemFile::kErrorNone)
            {
                bStreamed = true;
            }
            else
            {
                eError = arFile.ReadAsync(apBuffer, auiBytes, auiOffset, const_cast<LooseFileAsyncBase&>(*this));
                bStreamed = false;
            }
            return ConvertError(eError);
        }
    }
}
}   // namespace f4m_141b879c0

// @f4 0x141b87a90
namespace f4m_141b87a90 {
uint32_t FUN_141b47c40(uint32_t* state, void* a, void* b, void* c, void* owner);

// src: reasoned
struct Owner_141b87a90
{
    int32_t FUN_141b87a90(void* a, void* b, void* c, uint32_t* state);

    uint8_t unk00[0x68];
    bool    done; // 0x68
};

// Runs the step, keeps its result in the low 31 bits of the state, and maps it to a status code.
int32_t Owner_141b87a90::FUN_141b87a90(void* a, void* b, void* c, uint32_t* state)
{
    done = false;
    uint32_t result = FUN_141b47c40(state, a, b, c, this);
    *state = (*state & 0x80000000) | result;
    switch (result)
    {
    case 0:
        return 0;
    case 1:
        return 3;
    case 2:
        return 1;
    case 4:
        return 2;
    default:
        return 3;
    }
}
}   // namespace f4m_141b87a90

// @f4 0x141b87af0
namespace f4m_141b87af0 {
extern "C" char FUN_141b88090();

void FUN_141b87af0(const char* src, char* dst, const char** outStart, const char** outEnd)
{
    const char* start = src;
    const char* cur = src;
    int c;
    while ((c = *cur) != 0) {
        if (c == 0x2f || c == 0x5c) {
            ++cur;
            start = cur;
            *dst++ = FUN_141b88090();
        } else {
            *dst++ = (char)c;
            ++cur;
        }
    }
    *dst = 0;
    *outStart = start;
    *outEnd = cur;
}
}   // namespace f4m_141b87af0

// @f4 0x141b87b70
namespace f4m_141b87b70 {
extern "C" {
    
    int32_t FUN_141b47030();
}














void FUN_141b87b70(int32_t* out_val) {
    int32_t result = FUN_141b47030();
    
    
    out_val[0] &= 0x80000000;
    
    
    out_val[0] |= result;
}
}   // namespace f4m_141b87b70

// @f4 0x141b87b90
namespace f4m_141b87b90 {
// FUN_141b87b90: 78 bytes.
// src: PC_PDB_2019 0x141b87b90
// BSResource::`anonymous namespace'::LooseFileAsyncBase::Truncate
// Declaration: BSResource::ErrorCode Truncate(unsigned __int64 auiBytes, BSSystemFile const& arFile) const

namespace BSResource {

enum ErrorCode {
    kError_None = 0,
    kError_FileNotFound = 1,
    kError_PathNotFound = 2,
    kError_Generic = 3,
    kError_Unknown = 4
};

namespace LooseFileDetail {
class LooseFileAsyncBase;
}

} // namespace BSResource

class BSSystemFile;

namespace BSResource {
namespace LooseFileDetail {

class LooseFileAsyncBase {
public:
    ErrorCode Truncate(unsigned __int64 auiBytes, const BSSystemFile& arFile) const;
};

} // namespace LooseFileDetail
} // namespace BSResource

// Minimal stand-in for the PDB type (uiFlags at +0, hFile at +8).
class BSSystemFile {
    enum ErrorCode {
        kTruncateOk = 0,
        kTruncateNotFound = 1,
        kTruncateDenied = 2,
        kTruncateBadPath = 4
    };

    ErrorCode DoTruncate(unsigned __int64) const;

    friend class BSResource::LooseFileDetail::LooseFileAsyncBase;

public:
    unsigned int uiFlags;
    void* hFile;
};

// src: PC_PDB_2019 0x141b87b90
BSResource::ErrorCode BSResource::LooseFileDetail::LooseFileAsyncBase::Truncate(unsigned __int64 auiBytes, const BSSystemFile& arFile) const
{
    BSSystemFile::ErrorCode eErr = arFile.DoTruncate(auiBytes);

    const_cast<BSSystemFile&>(arFile).uiFlags &= 0x80000000u;
    const_cast<BSSystemFile&>(arFile).uiFlags |= static_cast<unsigned int>(eErr);

    switch (eErr) {
    case BSSystemFile::kTruncateOk:
        return BSResource::kError_None;
    case BSSystemFile::kTruncateNotFound:
        return BSResource::kError_Generic;
    case BSSystemFile::kTruncateDenied:
        return BSResource::kError_FileNotFound;
    case BSSystemFile::kTruncateBadPath:
        return BSResource::kError_PathNotFound;
    default:
        return BSResource::kError_Generic;
    }
}
}   // namespace f4m_141b87b90

// @f4 0x141b87c20
namespace f4m_141b87c20 {
uint64_t FUN_141b47dc0(uint64_t, uint32_t);

uint64_t FUN_141b87c20(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult1 = FUN_141b47dc0(arg1, static_cast<uint32_t>(static_cast<uint8_t>(arg3)));
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
        *reinterpret_cast<uint64_t*>(arg2) = value2;
        return callResult1;
    }
    *reinterpret_cast<uint64_t*>(arg2) = 0;
    return callResult1;
}
}   // namespace f4m_141b87c20

// @f4 0x141b87c70
namespace f4m_141b87c70 {
// src: PC_PDB_2019 0x141b87c70 (LooseFileAsyncBase::WaitOperation in BSResource/BSResourceLooseFiles.cpp)

// Stand-in declarations for the types this function needs; include/ does not define them yet.

class BSEventFlag;

// src: PC_PDB_2019 (BSSystemFileAsyncFunctor)
class BSSystemFileAsyncFunctor
{
public:
    virtual ~BSSystemFileAsyncFunctor();
    bool Wait(bool abBlock);

    volatile unsigned int uiState;     // 0x08
    unsigned int uiRequestingThread;   // 0x0c
    unsigned char Data[32];            // 0x10
};

namespace BSSystemFileStreamer
{
// src: PC_PDB_2019 (BSSystemFileStreamer::AsyncParams)
struct AsyncParams
{
    void FUN_141b48760();   // the blocking wait (its symbol name is not known)
    bool IsDone() const { unsigned int uiWanted = uiSignalsToWait; return uiSignal == uiWanted; }

    BSEventFlag* pEventFlag;           // 0x00
    unsigned __int64 uiRead;           // 0x08
    volatile unsigned int uiSignal;    // 0x10
    unsigned int uiPriority;           // 0x14
    unsigned int uiSignalsToWait;      // 0x18
    bool bCache;                       // 0x1c
};

// src: PC_PDB_2019 (BSSystemFileStreamer::ID)
struct ID
{
    unsigned int uiID;
};
}

namespace BSResource
{
enum ErrorCode
{
    RESOURCE_NONE = 0,
    RESOURCE_BUSY = 6
};

namespace AsyncStream
{
// src: PC_PDB_2019 (BSResource::AsyncStream::PacketAlignedBuffer)
struct PacketAlignedBuffer
{
    unsigned __int64 uiResultOffset;   // 0x00
    unsigned int uiBufferSize;         // 0x08
    void* pPacketBuffer;               // 0x10
    unsigned int uiDataRequestSize;    // 0x18
    unsigned int uiDataSize;           // 0x1c
    void* pDataStart;                  // 0x20
};
}

namespace
{
// The asynchronous reads of a loose file, through the file streamer or a plain async functor.
class LooseFileAsyncBase
{
public:
    class FunctorType : public BSSystemFileAsyncFunctor
    {
    public:
        unsigned __int64 uiTransferred;   // 0x30
    };

    ErrorCode WaitOperation(unsigned __int64& auiTransferred, bool abBlock);

    FunctorType Functor;                                  // 0x00
    BSSystemFileStreamer::AsyncParams Params;             // 0x38
    BSSystemFileStreamer::ID PathID;                      // 0x58
    AsyncStream::PacketAlignedBuffer* pCurrentBuffer;     // 0x60
    bool bUseStreamer;                                    // 0x68
};

// Waits for (or polls) the pending read; a finished packet-aligned read gets its data size and offset.
ErrorCode LooseFileAsyncBase::WaitOperation(unsigned __int64& auiTransferred, bool abBlock)
{
    ErrorCode eResult = RESOURCE_BUSY;
    if (bUseStreamer)
    {
        if (abBlock)
        {
            Params.FUN_141b48760();
            auiTransferred = Params.uiRead;
            eResult = RESOURCE_NONE;
        }
        else if (Params.IsDone())
        {
            auiTransferred = Params.uiRead;
            eResult = RESOURCE_NONE;
        }
        else
        {
            auiTransferred = 0;
        }
    }
    else
    {
        bool bDone = Functor.Wait(abBlock);
        auiTransferred = bDone ? Functor.uiTransferred : 0;
        eResult = bDone ? RESOURCE_NONE : eResult;
    }
    if (eResult == RESOURCE_NONE && pCurrentBuffer && auiTransferred)
    {
        unsigned __int64 uiLead = (char*)pCurrentBuffer->pDataStart - (char*)pCurrentBuffer->pPacketBuffer;
        if (auiTransferred > uiLead)
        {
            unsigned int uiSize = (unsigned int)auiTransferred - (unsigned int)uiLead;
            if (uiSize > pCurrentBuffer->uiDataRequestSize)
                uiSize = pCurrentBuffer->uiDataRequestSize;
            pCurrentBuffer->uiDataSize = uiSize;
            pCurrentBuffer->uiResultOffset += auiTransferred;
        }
        pCurrentBuffer = 0;
    }
    return eResult;
}
}
}
}   // namespace f4m_141b87c70

// @f4 0x141b87d50
namespace f4m_141b87d50 {
uint32_t FUN_141b47920(uint32_t* state);

// Runs the step on the state, keeps its result in the low 31 bits, and maps it to a status code.
int32_t FUN_141b87d50(uint32_t* state)
{
    uint32_t result = FUN_141b47920(state);
    *state = (*state & 0x80000000) | result;
    switch (result)
    {
    case 0:
        return 0;
    case 1:
        return 3;
    case 2:
        return 1;
    case 4:
        return 2;
    default:
        return 3;
    }
}
}   // namespace f4m_141b87d50

// @f4 0x141b87fa0
namespace f4m_141b87fa0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetModuleFileNameA(void* module, char* fileName, unsigned long size);

// Per-thread cache of the executable's directory.
extern __declspec(thread) char DAT_146a8c9e0[0x104];

struct PathPart
{
    char buffer[0x108];
    const char* data;
    uint16_t length;
    uint16_t unk112;

    PathPart() : data(0), length(0), unk112(0) {}

    uint32_t GetLength() const
    {
        if (length == 0xffff)
            return static_cast<uint32_t>(strlen(data));
        return length;
    }
};

void FUN_141b457e0(const char* path, PathPart& directory, PathPart& fileName);

void FUN_141b87fa0(char* buffer, uint32_t size)
{
    if (DAT_146a8c9e0[0] == 0)
    {
        PathPart directory;
        PathPart fileName;
        GetModuleFileNameA(0, DAT_146a8c9e0, 0x104);
        FUN_141b457e0(DAT_146a8c9e0, directory, fileName);
        DAT_146a8c9e0[static_cast<size_t>(directory.GetLength()) + 1] = 0;
    }
    strcpy_s(buffer, size, DAT_146a8c9e0);
}
}   // namespace f4m_141b87fa0
