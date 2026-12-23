// src/f4staging/f4blk_141b80000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x141b86000
namespace f4m_141b86000 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_141b86c10(void*);

void FUN_141b86000(Object* apArg1)
{
    FUN_141b86c10(&apArg1->m10);
}
}   // namespace f4m_141b86000

// @f4 0x141b86010
namespace f4m_141b86010 {
namespace BSResource {

// Loose-file backed resource stream.  // src: RTTI
class LooseFileStream {
public:
    virtual ~LooseFileStream();

    uint64_t FUN_141b86010();

    uint32_t unk08;
    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t unk2C;
    uint64_t unk30;
    uint32_t unk38;
};

// Virtual function slot 3: promotes the cached dword into the high half of a
// 64-bit result.
uint64_t LooseFileStream::FUN_141b86010()
{
    return (uint64_t)unk38 << 32;
}

}
}   // namespace f4m_141b86010

// @f4 0x141b86020
namespace f4m_141b86020 {
struct OwnerState;

struct Object_141b86020 {
    char* data;                                    
    Object_141b86020& FUN_141b41e70(const char* str);
};

struct Source_141b86020 {
    uint8_t unk00[0x18];                           
    Object_141b86020 first;                 
    Object_141b86020 second;                
};
void* FUN_141b41fe0(OwnerState*);
extern "C" int (*DAT_142c17fe0)(char* dest, size_t size, const char* src);
extern "C" int (*DAT_142c17918)(char* dest, size_t size, const char* src);

bool FUN_141b86020(Source_141b86020* source, Object_141b86020* result)
{
    if (reinterpret_cast<const char*>(FUN_141b41fe0(reinterpret_cast<OwnerState*>(&source->first))) == 0 ||
        reinterpret_cast<const char*>(FUN_141b41fe0(reinterpret_cast<OwnerState*>(&source->second))) == 0)
        return false;

    char buffer[0x104];
    DAT_142c17fe0(buffer, sizeof(buffer), reinterpret_cast<const char*>(FUN_141b41fe0(reinterpret_cast<OwnerState*>(&source->first))));
    DAT_142c17918(buffer, sizeof(buffer), reinterpret_cast<const char*>(FUN_141b41fe0(reinterpret_cast<OwnerState*>(&source->second))));
    result->FUN_141b41e70(buffer);
    return true;
}
}   // namespace f4m_141b86020

// @f4 0x141b86150
namespace f4m_141b86150 {
struct Target_141b86150 {
    uint8_t unk00[0x18];          
};

struct FileState_141b86150 {
    uint32_t status;              
    uint8_t unk04[0x0c];          
};

struct FileInfo_141b86150 {
    uint8_t unk00[0x08];          
    FILETIME modifiedTime;        
    uint8_t unk10[0x08];          
    uint32_t version;             
};

struct StreamId_141b86150 {
    uint32_t version;             
    uint8_t unk04[0x04];          
};

struct Stream_141b86150 {
    uint8_t unk000[0x08];         
    uint32_t infoVersion;         
    uint32_t flags;               
    Target_141b86150 target;      
    FileState_141b86150 file;     
    StreamId_141b86150 id;        
    FILETIME modifiedTime;        
    uint8_t unk048[0x08];         
    void* handle;                 
};

uint32_t FUN_141b87280(Target_141b86150* target, bool readOnly, uint32_t mode);
uint32_t FUN_141b47cf0(FileState_141b86150* file, FileInfo_141b86150* info);
void FUN_141b48800(StreamId_141b86150* id);
void FUN_141b48620(StreamId_141b86150* id);
void FUN_141b85bb0(Stream_141b86150* stream);

extern LONG (*DAT_142c17580)(const FILETIME*, const FILETIME*);

// src: PC_PDB_2019 0x141b86150
uint32_t FUN_141b86150(Stream_141b86150* stream)
{
    uint32_t flagBits = stream->flags;
    uint32_t error = FUN_141b87280(&stream->target, (flagBits & 1) != 0, 0);
    stream->handle = 0;

    if (error == 0) {
        FileInfo_141b86150 info;
        error = FUN_141b47cf0(&stream->file, &info);
        stream->file.status = (stream->file.status & 0x80000000) | error;
        if (error == 0) {
            stream->infoVersion = info.version;
            uint32_t idVersion = stream->id.version;

            StreamId_141b86150 tempId;
            tempId.version = 0xffffffff;
            FUN_141b48800(&tempId);

            if (idVersion != 0xffffffff) {
                if (DAT_142c17580(&stream->modifiedTime, &info.modifiedTime) != 0) {
                    stream->modifiedTime = info.modifiedTime;
                    FUN_141b48620(&stream->id);
                }
            } else if (stream->flags & 2) {
                FUN_141b85bb0(stream);
            }
        }
    }

    switch (error) {
    case 0: return 0;
    case 1: return 3;
    case 2: return 1;
    case 4: return 2;
    default: return 3;
    }
}
}   // namespace f4m_141b86150

// @f4 0x141b86250
namespace f4m_141b86250 {
// The base object with the byte flag at .tls+0x9d8.  src: reasoned name
struct LooseFileAsyncStream {
    char pad00[0x30];  // +0x000
    char sub30[0x70];  // +0x030
    char fieldA0[1];   // +0x0a0
};

// Runs the base read on the stream's sub-object.  src: reasoned name
extern "C" bool FUN_141b48150(void* self, void* destination, void* argument1,
                              void* argument2, uint32_t argument3, void* argument4);

// Handles the failure path.  src: reasoned name
extern "C" void FUN_141b48050();

// Per-thread state: a flag byte and a counter four bytes later.
// src: reasoned name
extern "C" __declspec(thread) uint8_t DAT_146a8c9d8;
extern "C" __declspec(thread) uint32_t DAT_146a8c9dc;

// Reads into the caller's destination while updating the thread state.
// src: reasoned name (LooseFileAsyncStream, virtual slot 10)
int32_t ReadAsync(LooseFileAsyncStream* self, void* argument1, void* argument2,
                  uint32_t argument3)
{
    if (!FUN_141b48150((char*)self + 0x30, (char*)self + 0xa0, argument1,
                       argument2, argument3, NULL))
        return 0;

    if (DAT_146a8c9d8 != 0) {
        FUN_141b48050();
        return 0;
    }

    ++DAT_146a8c9dc;
    return 0;
}
}   // namespace f4m_141b86250

// @f4 0x141b862c0
namespace f4m_141b862c0 {
uint64_t FUN_141b48150(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t, uint64_t);
uint64_t FUN_141b48050();

extern __declspec(thread) uint8_t DAT_146a8c9d8;
extern __declspec(thread) uint32_t DAT_146a8c9dc;

uint32_t FUN_141b862c0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t callResult351 = FUN_141b48150((arg1 + 0x28), arg1 + 0x38, arg2, arg3, static_cast<uint32_t>(arg4), 0);
    if (!(static_cast<uint8_t>(callResult351) == 0)) {
        const uint8_t value681 = DAT_146a8c9d8;
        if (!(value681 == 0)) {
            FUN_141b48050();
        } else {
            DAT_146a8c9dc = (DAT_146a8c9dc + 1);
        }
    }
    return 0;
}
}   // namespace f4m_141b862c0

// @f4 0x141b86330
namespace f4m_141b86330 {
void FUN_141b48800(int* value);

struct Object_141b86330 {
    char unk00[0x38];
    int handle;  // 38
};

// src: reasoned; true when the object has a handle (FUN_141b48800 runs on a scratch -1 first). Name unknown.
bool FUN_141b86330(const Object_141b86330* object)
{
    int handle = object->handle;
    int scratch = -1;
    FUN_141b48800(&scratch);
    return handle != -1;
}
}   // namespace f4m_141b86330

// @f4 0x141b86360
namespace f4m_141b86360 {
class BSEventFlag;
namespace BSResource { namespace { class LooseFileStream; } }

class BSSystemFile {
public:
    enum ErrorCode : int { kSuccess = 0 };
    mutable unsigned int uiFlags;
    void* hFile;
private:
    friend class BSResource::LooseFileStream;
    ErrorCode DoRead(void* apBuffer, uint64_t auiBytes, uint64_t& auiRead) const;
};

namespace BSSystemFileStreamer {
    struct ID {
        unsigned int value;
        ID() : value(~0u) {}
        ~ID();
    };

    BSSystemFile::ErrorCode ReadAt(const BSSystemFile*, const ID&, void*, uint64_t,
        uint64_t, uint64_t&, unsigned int, bool, BSEventFlag*);
}

namespace BSResource {
    // Enumerator names are inferred from the file error mapping.
    enum ErrorCode { kSuccess, kNotExist, kInvalidPath, kFileError };

    namespace { struct LooseFileSBTraits; }
    template <class Traits> class StreamBuffer;
}

BSResource::ErrorCode FUN_141b87580(BSResource::StreamBuffer<BSResource::LooseFileSBTraits>*,
    void*, uint64_t, uint64_t, uint64_t&);

namespace BSResource {
namespace {
    // Name inferred from the shared loose-file error mapping.
    inline ErrorCode ConvertErrorCode(BSSystemFile::ErrorCode error)
    {
        switch (error) {
        case 0: return kSuccess;
        case 1: return kFileError;
        case 2: return kNotExist;
        case 4: return kInvalidPath;
        default: return kFileError;
        }
    }

    class LooseFileStream {
    public:
        virtual ErrorCode DoRead(void* apBuffer, uint64_t auiBytes, uint64_t& auiRead) const;

        // Field names inferred from the file operations.
        mutable unsigned int uiSize;
        unsigned int uiFlags;
        BSFixedString prefix;
        BSFixedString directory;
        BSFixedString name;
        BSSystemFile file;
        BSSystemFileStreamer::ID id;
        FILETIME modificationTime;
        void* uiUnknown48; // meaning unknown
        mutable uint64_t uiPosition;
        StreamBuffer<LooseFileSBTraits>* pBuffer;
    };
}
}

// src: PC_PDB_2019 0x141b86360
BSResource::ErrorCode BSResource::LooseFileStream::DoRead(void* apBuffer, uint64_t auiBytes,
    uint64_t& auiRead) const
{
    ErrorCode result;
    if (pBuffer) {
        result = FUN_141b87580(pBuffer, apBuffer, uiPosition, auiBytes, auiRead);
    } else {
        unsigned int streamID = id.value;
        unsigned int invalidID = BSSystemFileStreamer::ID().value;
        result = kSuccess;
        if (streamID != invalidID && BSSystemFileStreamer::ReadAt(&file, id, apBuffer, auiBytes, uiPosition,
                auiRead, 0, true, 0) == BSSystemFile::kSuccess) {
            auiRead = auiRead < auiBytes ? auiRead : auiBytes;
        } else {
            BSSystemFile::ErrorCode error = file.DoRead(apBuffer, auiBytes, auiRead);
            file.uiFlags = (file.uiFlags & 0x80000000u) | error;
            result = ConvertErrorCode(static_cast<BSSystemFile::ErrorCode>(file.uiFlags & 0x3fffffffu));
        }
    }
    uiPosition += auiRead;
    uint64_t position = uiPosition;
    if (position > uiSize)
        uiSize = static_cast<unsigned int>(position);
    return result;
}
}   // namespace f4m_141b86360

// @f4 0x141b864a0
namespace f4m_141b864a0 {
class BSStringPool { public: class Entry; };
class BSFixedString { BSStringPool::Entry* pData; };
class BSEventFlag;
namespace BSResource { namespace { class LooseFileStream; } }

class BSSystemFile {
public:
    enum ErrorCode { kSuccess };
    mutable unsigned int uiFlags;
    void* hFile;
private:
    friend class BSResource::LooseFileStream;
    ErrorCode DoReadAt(void*, uint64_t, uint64_t, uint64_t&) const;
};

namespace BSSystemFileStreamer {
    struct ID {
        unsigned int uiID;
        ID() : uiID(~0u) {}
        ~ID();
    };

    BSSystemFile::ErrorCode ReadAt(const BSSystemFile*, const ID&, void*, uint64_t,
        uint64_t, uint64_t&, unsigned int, bool, BSEventFlag*);
}

namespace BSResource {
    // Reasoned names: values 1-3 are what system file errors 2, 4 and others map to.
    enum ErrorCode { kSuccess, kMissing, kBadPath, kFailed };
    namespace { struct LooseFileSBTraits; }
    template<class Traits> class StreamBuffer;
    class LooseFileLocation;
}

BSResource::ErrorCode FUN_141b87580(BSResource::StreamBuffer<BSResource::LooseFileSBTraits>*,
    void*, uint64_t, uint64_t, uint64_t&);

namespace BSResource {
    class StreamBase {
    public:
        virtual ~StreamBase();
        mutable uint32_t size;
        uint32_t flags;
    };

    class Stream : public StreamBase {
    public:
        virtual ErrorCode DoReadAt(void*, uint64_t, uint64_t, uint64_t&) const;
    };

namespace {
    // Field names inferred from loose file open, clone, seek and read operations.
    struct LooseFileStreamBase {
        BSFixedString prefix;
        BSFixedString directory;
        BSFixedString name;
        BSSystemFile file;
        BSSystemFileStreamer::ID id;
    };

    class LooseFileStream : public Stream, public LooseFileStreamBase {
    public:
        virtual ErrorCode DoReadAt(void* apBuffer, uint64_t auiBytes, uint64_t auiPos, uint64_t& auiRead) const;
        uint64_t uiUnknown40; // meaning unknown
        LooseFileLocation* location;
        uint64_t position;
        StreamBuffer<LooseFileSBTraits>* buffer;
    };
}
}

// src: PC_PDB_2019 0x141b864a0
BSResource::ErrorCode BSResource::LooseFileStream::DoReadAt(void* apBuffer, uint64_t auiBytes,
    uint64_t auiPos, uint64_t& auiRead) const
{
    ErrorCode result;
    if (buffer) {
        result = FUN_141b87580(buffer, apBuffer, auiPos, auiBytes, auiRead);
    } else {
        unsigned int streamID = id.uiID;
        unsigned int invalidID = BSSystemFileStreamer::ID().uiID;
        result = kSuccess;
        if (streamID == invalidID || BSSystemFileStreamer::ReadAt(&file, id, apBuffer,
                auiBytes, auiPos, auiRead, 0, true, 0) != BSSystemFile::kSuccess) {
            BSSystemFile::ErrorCode error = file.DoReadAt(apBuffer, auiBytes, auiPos, auiRead);
            file.uiFlags = (file.uiFlags & 0x80000000u) | error;
            error = static_cast<BSSystemFile::ErrorCode>(file.uiFlags & 0x3fffffffu);
            switch (error) {
            case 0: result = kSuccess; break;
            case 1: result = kFailed; break;
            case 2: result = kMissing; break;
            case 4: result = kBadPath; break;
            default: result = kFailed; break;
            }
        }
    }
    uint64_t end = auiPos + auiRead;
    if (end > size)
        size = static_cast<uint32_t>(end);
    return result;
}
}   // namespace f4m_141b864a0

// @f4 0x141b865e0
namespace f4m_141b865e0 {
namespace BSSystemFileStreamer {
    struct ID {
        unsigned int value;
        ID() : value(~0u) {}
        ~ID();
    };
}

namespace BSResource { namespace { class LooseFileStream; } }

class BSSystemFile {
public:
    // Enumerator names inferred from the seek and error mappings.
    enum SeekMode { kBegin, kCurrent, kEnd };
    enum ErrorCode { kSuccess };
    mutable unsigned int uiFlags;
    void* hFile;
private:
    friend class BSResource::LooseFileStream;
    ErrorCode DoSeek(int64_t, SeekMode, uint64_t&) const;
};

namespace BSResource {
    // Enumerator names inferred from the seek and error mappings.
    enum ErrorCode { kSuccess, kNotExist, kInvalidPath, kFileError };
    enum SeekMode { kBegin, kCurrent, kEnd };
    template<class Traits> class StreamBuffer;
    namespace {
        struct LooseFileSBTraits;

        class LooseFileStream {
        public:
            virtual ErrorCode DoSeek(int64_t aiOffset, SeekMode aeWhence, uint64_t& auiPos) const;

            // Field names inferred from the file operations.
            mutable unsigned int uiSize;
            unsigned int uiFlags;
            BSFixedString prefix;
            BSFixedString directory;
            BSFixedString name;
            BSSystemFile file;
            BSSystemFileStreamer::ID id;
            uint64_t uiUnknown40; // meaning unknown
            uint64_t uiUnknown48; // meaning unknown
            mutable uint64_t uiPosition;
            StreamBuffer<LooseFileSBTraits>* pBuffer;
        };
    }
}

// src: PC_PDB_2019 0x141b865e0
BSResource::ErrorCode BSResource::LooseFileStream::DoSeek(int64_t aiOffset, SeekMode aeWhence, uint64_t& auiPos) const
{
    ErrorCode result = kSuccess;
    bool useFile = false;
    if (!pBuffer) {
        unsigned int streamID = id.value;
        unsigned int invalidID = BSSystemFileStreamer::ID().value;
        if (streamID == invalidID)
            useFile = true;
    }
    if (useFile) {
        BSSystemFile::SeekMode mode = BSSystemFile::kCurrent;
        switch (aeWhence) {
        case kBegin: mode = BSSystemFile::kBegin; break;
        case kCurrent: mode = BSSystemFile::kCurrent; break;
        case kEnd: mode = BSSystemFile::kEnd; break;
        }
        BSSystemFile::ErrorCode error = file.DoSeek(aiOffset, mode, uiPosition);
        file.uiFlags = (file.uiFlags & 0x80000000u) | error;
        BSSystemFile::ErrorCode fileError = static_cast<BSSystemFile::ErrorCode>(file.uiFlags & 0x3fffffffu);
        ErrorCode converted;
        switch (fileError) {
        case 0: converted = kSuccess; break;
        case 1: converted = kFileError; break;
        case 2: converted = kNotExist; break;
        case 4: converted = kInvalidPath; break;
        default: converted = kFileError; break;
        }
        result = converted;
    } else {
        int64_t position = uiPosition;
        int64_t size = uiSize;
        switch (aeWhence) {
        case kBegin: position = aiOffset; break;
        case kCurrent: position += aiOffset; break;
        case kEnd: position = size + aiOffset; break;
        }
        if (position < 0)
            position = 0;
        else if (position >= size)
            position = size;
        uiPosition = position;
    }
    auiPos = uiPosition;
    uint64_t position = uiPosition;
    if (position > uiSize)
        uiSize = static_cast<unsigned int>(position);
    return result;
}
}   // namespace f4m_141b865e0

// @f4 0x141b86720
namespace f4m_141b86720 {
// src: PC_PDB_2019 0x141b86720

// Stand-in declarations for the types this function needs; include/ does not define them yet.

class BSEventFlag;

namespace BSResource
{
namespace
{
class LooseFileSBTraits;
class LooseFileStream;
}
}

// src: PC_PDB_2019 (BSSystemFile)
class BSSystemFile
{
public:
    enum ErrorCode
    {
        BSSF_NONE = 0,
        BSSF_NOT_EXIST = 1,
        BSSF_INVALID_PATH = 2,
        BSSF_FILE_ERROR = 3,
        BSSF_INVALID_TYPE = 4
    };

    unsigned int uiFlags;   // 0x00: the last error, with the top bit kept
    void* hFile;            // 0x08

private:
    friend class BSResource::LooseFileSBTraits;
    friend class BSResource::LooseFileStream;

    ErrorCode DoReadAt(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned __int64& auiRead) const;
    ErrorCode DoWrite(const void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& auiWritten) const;
    ErrorCode DoSetEndOfFile() const;
};

namespace BSSystemFileStreamer
{
// src: PC_PDB_2019 (BSSystemFileStreamer::ID)
struct ID
{
    ID() : uiID(0xffffffff) {}
    ~ID();
    bool operator!=(const ID& arOther) const { return uiID != arOther.uiID; }

    unsigned int uiID;
};

BSSystemFile::ErrorCode ReadAt(const BSSystemFile* apFile, const ID& arID, void* apBuffer, unsigned __int64 auiBytes,
                               unsigned __int64 auiPos, unsigned __int64& auiRead, unsigned int auiFlags, bool abWait,
                               BSEventFlag* apFlag);
}

namespace BSResource
{
enum ErrorCode
{
    RESOURCE_NONE = 0,
    RESOURCE_NOT_EXIST = 1,
    RESOURCE_INVALID_PATH = 2,
    RESOURCE_FILE_ERROR = 3,
    RESOURCE_INVALID_PARAM = 8
};

namespace
{
// The stream behaviour of loose files: read through the file streamer when the file has one.
class LooseFileSBTraits
{
public:
    ErrorCode ReadAt(BSSystemFile& arStream, void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos,
                     unsigned __int64& auiRead);
    ErrorCode Write(BSSystemFile& arStream, const void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& auiWritten);

    BSSystemFileStreamer::ID kStreamerID;   // 0x00
};

inline ErrorCode ConvertError(BSSystemFile::ErrorCode aeError)
{
    switch (aeError)
    {
    case BSSystemFile::BSSF_NONE:
        return RESOURCE_NONE;
    case BSSystemFile::BSSF_NOT_EXIST:
        return RESOURCE_FILE_ERROR;
    case BSSystemFile::BSSF_INVALID_PATH:
        return RESOURCE_NOT_EXIST;
    case BSSystemFile::BSSF_INVALID_TYPE:
        return RESOURCE_INVALID_PATH;
    default:
        return RESOURCE_FILE_ERROR;
    }
}

// src: PC_PDB_2019 (BSResource::Stream), the part this function uses
class Stream
{
public:
    virtual ~Stream();
    virtual ErrorCode DoSetEndOfStream() = 0;

    unsigned int uiTotalSize;     // 0x08
};

// A stream over a loose file on disk.
class LooseFileStream : public Stream
{
public:
    virtual ErrorCode DoSetEndOfStream();

    unsigned char pad10[0x18];
    BSSystemFile kFile;           // 0x28
    unsigned char pad38[0x18];
    unsigned int uiPosition;      // 0x50
};

// Ends the file at the current position.
ErrorCode LooseFileStream::DoSetEndOfStream()
{
    BSSystemFile::ErrorCode eError = kFile.DoSetEndOfFile();
    kFile.uiFlags &= 0x80000000;
    kFile.uiFlags |= eError;
    ErrorCode eResult = ConvertError(eError);
    if (eResult == RESOURCE_NONE)
        uiTotalSize = uiPosition;
    return eResult;
}
}
}
}   // namespace f4m_141b86720

// @f4 0x141b867a0
namespace f4m_141b867a0 {
struct ReadRequest;
struct ReadCompletion
{
    void* callback;
    void* context;
    void* state;
};

struct AlignedReader
{
    void* stream;
};

struct StreamReader
{
    const void* dispatchTable;
    void* source;
    uint32_t alignment;
    uint32_t flags;
    uint64_t streamOffset;
    uint64_t streamLength;
    void* readState;
    ReadCompletion completion;
    AlignedReader reader;
};

uint32_t FUN_141b87930(AlignedReader* reader, ReadRequest* request, uint32_t length,
                       uint64_t offset, ReadCompletion* completion, uint32_t alignment);

uint32_t FUN_141b867a0(StreamReader* reader, ReadRequest* request, uint32_t length, uint64_t offset)
{
    return FUN_141b87930(&reader->reader, request, length, offset,
                         &reader->completion, reader->alignment);
}
}   // namespace f4m_141b867a0

// @f4 0x141b867d0
namespace f4m_141b867d0 {
struct Request_141b867d0;

struct Reader_141b867d0
{
    uint32_t FUN_141b879c0(void* buffer, uint64_t bytes, uint64_t* read, Request_141b867d0* request);
};

struct Request_141b867d0
{
    uint8_t unk00[0x18];
};

struct Stream_141b867d0
{
    uint32_t FUN_141b867d0(void* buffer, uint64_t bytes, uint64_t* read);

    uint8_t           unk00[0x30];
    Request_141b867d0 request; // 0x30
    Reader_141b867d0  reader;  // 0x48
};

// Reads through the stream's reader, using the stream's own request block.
uint32_t Stream_141b867d0::FUN_141b867d0(void* buffer, uint64_t bytes, uint64_t* read)
{
    return reader.FUN_141b879c0(buffer, bytes, read, &request);
}
}   // namespace f4m_141b867d0

// @f4 0x141b867f0
namespace f4m_141b867f0 {
struct Part28_FUN_141b867f0 { void* a; void* b; };
struct Part38_FUN_141b867f0 { void* a; };

uint32_t FUN_141b483f0(Part28_FUN_141b867f0* first, Part38_FUN_141b867f0* second, void* a, void* b, void* c,
                       uint32_t d, void* e, void* f, void* g, bool flag, void* zero);

class Holder_FUN_141b867f0 {
public:
    uint32_t FUN_141b867f0(void* a, void* b, void* c, uint32_t d, void* e, void* f, void* g);

    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    Part28_FUN_141b867f0 part28;
    Part38_FUN_141b867f0 part38;
};

uint32_t Holder_FUN_141b867f0::FUN_141b867f0(void* a, void* b, void* c, uint32_t d, void* e, void* f, void* g)
{
    uint32_t result = 8;
    if (!FUN_141b483f0(&part28, &part38, a, b, c, d, e, f, g, true, 0))
        result = 0;
    return result;
}
}   // namespace f4m_141b867f0

// @f4 0x141b86870
namespace f4m_141b86870 {
struct Inner_141b86870
{
    char unk00[0x68];      
    bool flag;             
};

struct State_141b86870
{
    char unk00[0x30];          
    uint32_t status;           
    char unk34[0x14];          
    Inner_141b86870 inner;     
};

uint32_t FUN_141b47c40(uint32_t* status, void* arg2, void* arg3, void* arg4, Inner_141b86870* inner);

uint32_t FUN_141b86870(State_141b86870* state, void* arg2, void* arg3, void* arg4)
{
    Inner_141b86870* inner = &state->inner;
    uint32_t* status = &state->status;
    inner->flag = false;
    uint32_t result = FUN_141b47c40(status, arg2, arg3, arg4, inner);
    *status &= 0x80000000;
    *status |= result;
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
}   // namespace f4m_141b86870

// @f4 0x141b868d0
namespace f4m_141b868d0 {
// The animation sub-object the object holds at 0x30.  src: reasoned name
struct AnimState {
    uint32_t flags;  // +0x00
};

// The object being re-evaluated.  src: reasoned name
struct AnimObject {
    char pad00[0x30];
    AnimState state;  // +0x30
};

// Re-evaluates the state and returns its new flag word.  src: reasoned name
extern "C" uint32_t FUN_141b47030(AnimState* state);

// Updates the state's flag word and maps the value to its result code.
// src: reasoned name
uint32_t FUN_141b868d0(AnimObject* self)
{
    uint32_t value = FUN_141b47030(&self->state);
    self->state.flags = (self->state.flags & 0x80000000) | value;

    switch (value)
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
}   // namespace f4m_141b868d0

// @f4 0x141b86920
namespace f4m_141b86920 {
struct Object;

struct Object
{
    uint8_t pad0[0x48];
    unsigned char m48; // +0x48
};

void FUN_141b87c70(void*);

void FUN_141b86920(Object* apArg1)
{
    FUN_141b87c70(&apArg1->m48);
}
}   // namespace f4m_141b86920

// @f4 0x141b86930
namespace f4m_141b86930 {
extern "C" bool FUN_141b48030(void* self);
extern "C" void FUN_141b484d0(void* self, uint32_t a, bool b, void* c);

extern "C" uint32_t FUN_141b86930(void* self, void* a, uint32_t b, void* c)
{
    if (FUN_141b48030(self)) {
        FUN_141b484d0(a, b, true, c);
        return 0;
    }
    return 8;
}
}   // namespace f4m_141b86930

// @f4 0x141b86990
namespace f4m_141b86990 {
struct Stream
{
    uint8_t pad0[0x8];
    uint32_t maxSize;
    uint8_t padc[0x1c];
    uint32_t status;
    uint8_t pad2c[0x24];
    uint64_t offset;
    void* writer;
};

extern "C" uint32_t __cdecl FUN_141b47920(uint32_t* status);
extern "C" uint32_t __cdecl FUN_141b87da0(void* writer, const void* buffer, uint64_t bytes, uint64_t count, uint64_t* written);

uint32_t FUN_141b86990(Stream* a1, const void* a2, uint64_t a3, uint64_t* a4)
{
    uint32_t result;
    if (a1->writer != 0)
    {
        result = FUN_141b87da0(a1->writer, a2, a1->offset, a3, a4);
    }
    else
    {
        uint32_t error = FUN_141b47920(&a1->status);
        (&a1->status)[0] &= 0x80000000u;
        (&a1->status)[0] |= error;
        int32_t iState = (int32_t)(a1->status & 0x3FFFFFFFu);
        switch (iState)
        {
        case 0:
            result = 0;
            break;
        case 1:
            result = 3;
            break;
        case 2:
            result = 1;
            break;
        case 4:
            result = 2;
            break;
        default:
            result = 3;
            break;
        }
    }
    a1->offset += *a4;
    uint64_t currentOffset = a1->offset;
    uint32_t limit = a1->maxSize;
    if (currentOffset <= limit)
        return result;
    (&a1->maxSize)[0] = (uint32_t)currentOffset;
    return result;
}
}   // namespace f4m_141b86990

// @f4 0x141b86a30
namespace f4m_141b86a30 {
class BSSystemFile
{
public:
    enum ErrorCode
    {
        BSSYSTEMFILE_ERROR_NONE = 0,
        BSSYSTEMFILE_ERROR_NOT_EXIST = 1,
        BSSYSTEMFILE_ERROR_INVALID_PATH = 2,
        BSSYSTEMFILE_ERROR_FILE_LOCKED = 4
    };

    // low 31 bits: the last error; the top bit is a separate flag
    unsigned int uiErrorAndFlag;

private:
    friend struct BSSystemFileReader;
    ErrorCode DoRead(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& auiRead) const;
};

namespace BSResource
{
    enum ErrorCode
    {
        RESOURCE_ERROR_NONE = 0,
        RESOURCE_ERROR_NOT_FOUND = 1,
        RESOURCE_ERROR_INVALID_PATH = 2,
        RESOURCE_ERROR_FILE_ERROR = 3
    };

    namespace
    {
        struct LooseFileSBTraits
        {
            unsigned int uiStreamerID;
        };
    }

    template <class Traits>
    class StreamBuffer : public Traits
    {
    public:
        ErrorCode Fill(void*& apBuffer, unsigned __int64& auiAvailBytes);

        BSSystemFile& rStream;
        unsigned __int64 uiStartPosInStream;
        unsigned __int64 uiEndPosInStream;
        unsigned __int64 uiPosInStream;
        unsigned int uiBufferSize;
        void* pBuffer;
        unsigned int uiFlags;
    };
}

// BSResource::`anonymous namespace'::LooseFileSBTraits::ReadAt
int FUN_141b877f0(BSResource::LooseFileSBTraits* apTraits, BSSystemFile& arStream, void* apBuffer, unsigned int auiBytes,
                  unsigned __int64 auiPos, unsigned __int64& auiRead);

struct BSSystemFileReader
{
    static BSSystemFile::ErrorCode Read(BSSystemFile& arFile, void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& auiRead)
    {
        BSSystemFile::ErrorCode eResult = arFile.DoRead(apBuffer, auiBytes, auiRead);
        arFile.uiErrorAndFlag = (arFile.uiErrorAndFlag & 0x80000000) | eResult;
        return eResult;
    }
};

inline BSResource::ErrorCode ConvertSystemFileError(BSSystemFile::ErrorCode aeError)
{
    switch (aeError)
    {
    case BSSystemFile::BSSYSTEMFILE_ERROR_NONE:
        return BSResource::RESOURCE_ERROR_NONE;
    case BSSystemFile::BSSYSTEMFILE_ERROR_NOT_EXIST:
        return BSResource::RESOURCE_ERROR_FILE_ERROR;
    case BSSystemFile::BSSYSTEMFILE_ERROR_INVALID_PATH:
        return BSResource::RESOURCE_ERROR_NOT_FOUND;
    case BSSystemFile::BSSYSTEMFILE_ERROR_FILE_LOCKED:
        return BSResource::RESOURCE_ERROR_INVALID_PATH;
    default:
        return BSResource::RESOURCE_ERROR_FILE_ERROR;
    }
}

// src: PC_PDB_2019 0x141b86a30
template <>
BSResource::ErrorCode BSResource::StreamBuffer<BSResource::LooseFileSBTraits>::Fill(void*& apBuffer, unsigned __int64& auiAvailBytes)
{
    unsigned __int64 uimoved = 0;
    ErrorCode eResult = (ErrorCode)FUN_141b877f0(this, rStream, pBuffer, uiBufferSize, uiPosInStream, uimoved);
    if (eResult)
    {
        eResult = ConvertSystemFileError(BSSystemFileReader::Read(rStream, pBuffer, uiBufferSize, uimoved));
    }
    auiAvailBytes = (unsigned int)uimoved;
    apBuffer = pBuffer;
    if (uimoved)
    {
        uiStartPosInStream = uiPosInStream;
        uiPosInStream = uiPosInStream + uimoved;
        uiEndPosInStream = uiPosInStream;
    }
    return eResult;
}
}   // namespace f4m_141b86a30

// @f4 0x141b86b10
namespace f4m_141b86b10 {
// src: PC_PDB_2019 0x141b86b10

// Stand-in declarations for the types this function needs; include/ does not define them yet.

class BSEventFlag;

namespace BSResource
{
namespace
{
class LooseFileSBTraits;
}
}

// src: PC_PDB_2019 (BSSystemFile)
class BSSystemFile
{
public:
    enum ErrorCode
    {
        BSSF_NONE = 0,
        BSSF_NOT_EXIST = 1,
        BSSF_INVALID_PATH = 2,
        BSSF_FILE_ERROR = 3,
        BSSF_INVALID_TYPE = 4
    };

    unsigned int uiFlags;   // 0x00: the last error, with the top bit kept
    void* hFile;            // 0x08

private:
    friend class BSResource::LooseFileSBTraits;

    ErrorCode DoReadAt(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned __int64& auiRead) const;
    ErrorCode DoWrite(const void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& auiWritten) const;
};

namespace BSSystemFileStreamer
{
// src: PC_PDB_2019 (BSSystemFileStreamer::ID)
struct ID
{
    ID() : uiID(0xffffffff) {}
    ~ID();
    bool operator!=(const ID& arOther) const { return uiID != arOther.uiID; }

    unsigned int uiID;
};

BSSystemFile::ErrorCode ReadAt(const BSSystemFile* apFile, const ID& arID, void* apBuffer, unsigned __int64 auiBytes,
                               unsigned __int64 auiPos, unsigned __int64& auiRead, unsigned int auiFlags, bool abWait,
                               BSEventFlag* apFlag);
}

namespace BSResource
{
enum ErrorCode
{
    RESOURCE_NONE = 0,
    RESOURCE_NOT_EXIST = 1,
    RESOURCE_INVALID_PATH = 2,
    RESOURCE_FILE_ERROR = 3,
    RESOURCE_INVALID_PARAM = 8
};

namespace
{
// The stream behaviour of loose files: read through the file streamer when the file has one.
class LooseFileSBTraits
{
public:
    ErrorCode ReadAt(BSSystemFile& arStream, void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos,
                     unsigned __int64& auiRead);
    ErrorCode Write(BSSystemFile& arStream, const void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& auiWritten);

    BSSystemFileStreamer::ID kStreamerID;   // 0x00
};

inline ErrorCode ConvertError(BSSystemFile::ErrorCode aeError)
{
    switch (aeError)
    {
    case BSSystemFile::BSSF_NONE:
        return RESOURCE_NONE;
    case BSSystemFile::BSSF_NOT_EXIST:
        return RESOURCE_FILE_ERROR;
    case BSSystemFile::BSSF_INVALID_PATH:
        return RESOURCE_NOT_EXIST;
    case BSSystemFile::BSSF_INVALID_TYPE:
        return RESOURCE_INVALID_PATH;
    default:
        return RESOURCE_FILE_ERROR;
    }
}

inline ErrorCode LooseFileSBTraits::Write(BSSystemFile& arStream, const void* apBuffer, unsigned __int64 auiBytes,
                                         unsigned __int64& auiWritten)
{
    BSSystemFile::ErrorCode eError = arStream.DoWrite(apBuffer, auiBytes, auiWritten);
    arStream.uiFlags &= 0x80000000;
    arStream.uiFlags |= eError;
    return ConvertError(eError);
}

template <class Traits>
class StreamBuffer : public Traits
{
public:
    ErrorCode Flush();

    BSSystemFile& rStream;                 // 0x08
    unsigned __int64 uiStartPosInStream;   // 0x10
    unsigned __int64 uiEndPosInStream;     // 0x18
    unsigned __int64 uiPosInStream;        // 0x20
    unsigned int uiBufferSize;             // 0x28
    void* pBuffer;                         // 0x30
    unsigned int uiFlags;                  // 0x38: 2 = the buffer holds data to write
};

// Writes the buffered bytes back to the stream.
template <>
ErrorCode StreamBuffer<LooseFileSBTraits>::Flush()
{
    ErrorCode eResult = RESOURCE_INVALID_PARAM;
    if (uiFlags & 2)
    {
        if (uiStartPosInStream < uiPosInStream && uiPosInStream <= uiEndPosInStream)
        {
            unsigned __int64 uiwrite = 0;
            eResult = this->Write(rStream, pBuffer, uiPosInStream - uiStartPosInStream, uiwrite);
        }
        else
        {
            eResult = RESOURCE_NONE;
        }
    }
    return eResult;
}
}
}
}   // namespace f4m_141b86b10

// @f4 0x141b86de0
namespace f4m_141b86de0 {
namespace BSResource {
    namespace { struct LooseFileSBTraits; }
    template<class Traits> struct StreamBuffer;
}

class BSSystemFile {
public:
    enum ErrorCode { kOK };  // values guessed
    unsigned int uiFlags;
private:
    template<class Traits> friend struct BSResource::StreamBuffer;
    ErrorCode DoRead(void*, uint64_t, uint64_t&) const;
};

namespace BSSystemFileStreamer {
    struct ID { unsigned int uiID; };
}

namespace BSResource {
    enum ErrorCode { kOK, kError1, kError2, kError3 };  // value names guessed
    namespace {
        struct LooseFileSBTraits { BSSystemFileStreamer::ID streamID; };  // field name guessed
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

        ErrorCode LockAtRead(void*& apBuffer, uint64_t& auiAvailBytes, uint64_t auiPosition);
    };
}

BSResource::ErrorCode FUN_141b877f0(const BSSystemFileStreamer::ID&, BSSystemFile&, void*, uint64_t, uint64_t, uint64_t&);
BSResource::ErrorCode FUN_141b87220(BSSystemFile&, int64_t, uint64_t&);

namespace BSResource {
// src: PC_PDB_2019 0x141b86de0
template<>
ErrorCode StreamBuffer<LooseFileSBTraits>::LockAtRead(void*& apBuffer, uint64_t& auiAvailBytes, uint64_t auiPosition)
{
    uiFlags |= 1;
    ErrorCode result = kOK;
    if (uiEndPosInStream == uiStartPosInStream || auiPosition < uiStartPosInStream || auiPosition >= uiEndPosInStream) {
        uint64_t aligned = auiPosition - auiPosition % uiBufferSize;
        if (aligned < uiStartPosInStream || aligned >= uiEndPosInStream) {
            uint64_t uimoved = 0;
            result = FUN_141b877f0(streamID, rStream, pBuffer, uiBufferSize, aligned, uimoved);
            if (result == kOK) {
                if (uimoved) {
                    uiStartPosInStream = aligned;
                    uiPosInStream = aligned + uimoved;
                    uiEndPosInStream = uiPosInStream;
                }
            } else {
                int64_t delta = aligned - uiPosInStream;
                if (delta) {
                    result = FUN_141b87220(rStream, delta, uiPosInStream);
                    if (result != kOK)
                        return result;
                }
                BSSystemFile& file = rStream;
                BSSystemFile::ErrorCode error = file.DoRead(pBuffer, uiBufferSize, uimoved);
                file.uiFlags = (file.uiFlags & 0x80000000u) | error;
                switch (error) {
                case 0: result = kOK; break;
                case 1: result = kError3; break;
                case 2: result = kError1; break;
                case 4: result = kError2; break;
                default: result = kError3; break;
                }
                if (uimoved) {
                    uiStartPosInStream = uiPosInStream;
                    uiPosInStream += uimoved;
                    uiEndPosInStream = uiPosInStream;
                }
            }
        }
    }
    if (result == kOK) {
        if (uiStartPosInStream < uiEndPosInStream && uiStartPosInStream <= auiPosition && auiPosition < uiEndPosInStream) {
            apBuffer = static_cast<char*>(pBuffer) + (auiPosition - uiStartPosInStream);
            auiAvailBytes = uiEndPosInStream - auiPosition;
        } else {
            auiAvailBytes = 0;
        }
    }
    return result;
}
}
}   // namespace f4m_141b86de0

// @f4 0x141b86f80
namespace f4m_141b86f80 {
typedef unsigned __int64 FilePosition;
struct BSSystemFile {
  unsigned state;
  void *file;
};
enum BufferResult { Success, FileNotFound, InvalidPath, FileError };
extern int FUN_141b47920(BSSystemFile *, const void *, FilePosition,
                         FilePosition &);
extern int FUN_141b47a60(BSSystemFile *, __int64, unsigned, FilePosition &);
extern int FUN_141b477e0(BSSystemFile *, void *, FilePosition, FilePosition &);
struct BufferedFile {
  void *methods;
  BSSystemFile *file;
  FilePosition start, end, position;
  unsigned capacity;
  char *buffer;
  unsigned flags;
};
extern BufferResult FUN_141b877f0(BufferedFile *, BSSystemFile *, char *,
                                  unsigned, FilePosition, FilePosition &);
inline BufferResult recordStatus(BSSystemFile *file, int code) {
  file->state = (file->state & 0x80000000u) | code;
  BufferResult result;
  switch (code) {
  case 0:
    result = Success;
    break;
  case 2:
    result = FileNotFound;
    break;
  case 4:
    result = InvalidPath;
    break;
  case 1:
    result = FileError;
    break;
  default:
    result = FileError;
    break;
  }
  return result;
}
BufferResult FUN_141b86f80(BufferedFile *stream, char *&data,
                           FilePosition &available, FilePosition requested) {
  BufferResult result = Success;
  stream->flags |= 1;
  if (requested < stream->start || stream->end <= requested) {
    if (stream->start < stream->position && stream->position <= stream->end) {
      FilePosition written = 0;
      BSSystemFile *file = stream->file;
      result = recordStatus(
          file, FUN_141b47920(file, stream->buffer,
                              stream->position - stream->start, written));
    }
    if (result == Success) {
      if (requested != stream->end) {
        FilePosition within = requested % stream->capacity;
        FilePosition aligned = requested - within;
        __int64 distance = aligned - stream->position;
        if (distance) {
          BSSystemFile *file = stream->file;
          result = recordStatus(
              file, FUN_141b47a60(file, distance, 1, stream->position));
          if (result == Success && within) {
            FilePosition bytes = 0;
            result = FUN_141b877f0(stream, stream->file, stream->buffer,
                                   stream->capacity, stream->position, bytes);
            if (result != Success) {
              file = stream->file;
              result =
                  recordStatus(file, FUN_141b477e0(file, stream->buffer,
                                                   stream->capacity, bytes));
              if (result == Success && bytes) {
                file = stream->file;
                result = recordStatus(
                    file, FUN_141b47a60(file, -static_cast<__int64>(bytes), 1,
                                        aligned));
              }
            }
          }
          stream->start = aligned;
          stream->end = aligned + stream->capacity;
          stream->position = requested;
        }
      } else {
        stream->start = stream->position;
        stream->end = stream->start + stream->capacity;
      }
    }
  }
  if (result == Success) {
    if (stream->start < stream->end && stream->start <= requested &&
        requested < stream->end) {
      data = stream->buffer + (requested - stream->start);
      available = stream->end - requested;
    } else
      available = 0;
  }
  return result;
}
}   // namespace f4m_141b86f80
